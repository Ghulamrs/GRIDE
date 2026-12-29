#include "asm.h"
#include "x64.h"
#include "mscoff.h"
#include <cstdio>
#include <cstring>
#include <fstream>
#include <thread>

static std::string object_name(const std::string &in)
{
    size_t dot = in.find_last_of('.');
    size_t slash = in.find_last_of("/\\");
    if (dot == std::string::npos || (slash != std::string::npos && dot < slash))
        return in + ".obj";
    return in.substr(0, dot) + ".obj";
}

#include <exception>
#include <new>

/* a job's failure is its own: memory that ran out or a stream that broke is recorded
   against the file, and the other jobs finish */
static void job(Assembler *a, bool *ok)
{
    try {
        *ok = a->run();
    } catch (const std::bad_alloc &) {
        a->fail("out of memory");
        *ok = false;
    } catch (const std::exception &e) {
        a->fail(std::string("internal error: ") + e.what());
        *ok = false;
    }
}

/* 1.0 is the first number this assembler has had (2026-11-12). It came into GRIDE on 2026-10-16 with no number
   and no --version, taking ml64's switches; its own tree and its own history, so its own number from here.
   1.2 (2026-12-22): the packed SSE2 operations c90 1.31 writes for its loops at -O2 - PADDD, PSUBD, PCMPGTD,
   PMULUDQ, PMADDWD, the packed shifts by a constant, ADDPS and its kin (x64_encode.cpp).
   1.3 (2026-12-24): SSSE3's PABSD and SSE4.1's PMINSD, PMAXSD, PMINUD, PMAXUD and PMULLD (66 0F 38 op), which
   c90 1.35 writes for its loops where the processor has them (tests\sse41.asm). */
#define MASM_VERSION "1.3"

static int usage()
{
    fprintf(stderr, "usage: masm -t x64 [-g] file.asm... [-o out.obj]\n"
                    "       masm /c [/nologo] [/Zi] [/Fo out.obj] file.asm      (ml64's spelling, x64)\n"
                    "       masm --version\n"
                    "  -g, /Zi or /Zd: CodeView line records for the .asm's own lines; a file with .FILE\n"
                    "  and .LINE directives gets the source lines they name without being asked\n");
    return 2;
}

int main(int argc, char **argv)
{
    std::string target;
    std::string output;
    std::vector<std::string> inputs;
    bool debug = false;
    for (int i = 1; i < argc; i++) {
        /* the shape every program of the toolchain answers in: its name, its number and what it is, then the
           copyright on a line of its own - on stdout and with 0, a question answered */
        if (strcmp(argv[i], "--version") == 0) {
            printf("masm " MASM_VERSION " - x64 assembler, MASM syntax\n"
                   "\xc2\xa9" "2026 G. R. Akhtar\n");
            return 0;
        }
        if (strcmp(argv[i], "-t") == 0 && i + 1 < argc) target = argv[++i];
        else if (strcmp(argv[i], "-o") == 0 && i + 1 < argc) output = argv[++i];
        else if (strcmp(argv[i], "-g") == 0) debug = true;
        else if (argv[i][0] == '/' && !std::ifstream(argv[i]).good() &&
                 ((strchr(argv[i] + 1, '/') == 0 && strchr(argv[i] + 1, '\\') == 0) ||
                  strncmp(argv[i], "/Fo", 3) == 0)) {
            /* ml64's own options, so that a build which ran `ml64 /nologo /c /Fo x.obj x.asm`
               runs this instead: /c and /nologo say nothing here, /Fo names the object, the
               listing and warning switches are taken and ignored. A Unix path also starts
               with a slash, and is one when it has another slash in it or exists - except
               that /Fo with the path attached, as shalimar writes it, has slashes of its own.
               /Zi and /Zd ask for CodeView, as ml64's do */
            target = "x64";
            if (strcmp(argv[i], "/Zi") == 0 || strcmp(argv[i], "/Zd") == 0) debug = true;
            if (strncmp(argv[i], "/Fo", 3) == 0) {
                if (argv[i][3] != '\0') output = argv[i] + 3;
                else if (i + 1 < argc) output = argv[++i];
                else return usage();
            } else if (strcmp(argv[i], "/c") != 0 && strcmp(argv[i], "/nologo") != 0 &&
                       strncmp(argv[i], "/W", 2) != 0 && strncmp(argv[i], "/Fl", 3) != 0 &&
                       strncmp(argv[i], "/Zi", 3) != 0 && strncmp(argv[i], "/Cp", 3) != 0 &&
                       strncmp(argv[i], "/Cx", 3) != 0 && strncmp(argv[i], "/Zd", 3) != 0 &&
                       strncmp(argv[i], "/Sa", 3) != 0 && strncmp(argv[i], "/Ta", 3) != 0) {
                fprintf(stderr, "asm: option %s is not one this assembler takes\n", argv[i]);
                return usage();
            }
        }
        else if (argv[i][0] == '-') return usage();
        else inputs.push_back(argv[i]);
    }
    if (inputs.empty() || (!output.empty() && inputs.size() > 1))
        return usage();
    if (target != "x64") {
        fprintf(stderr, "target '%s' is not available in this version\n", target.c_str());
        return 2;
    }

    size_t n = inputs.size();
    std::vector<std::string> outputs(n);
    for (size_t i = 0; i < n; i++) {
        outputs[i] = output.empty() ? object_name(inputs[i]) : output;
        /* two jobs writing one object would race; the second name is refused before either runs */
        for (size_t k = 0; k < i; k++)
            if (outputs[k] == outputs[i]) {
                fprintf(stderr, "%s and %s would both write %s\n", inputs[k].c_str(), inputs[i].c_str(), outputs[i].c_str());
                return 2;
            }
    }
    std::vector<Assembler *> jobs(n);
    for (size_t i = 0; i < n; i++)
        jobs[i] = new Assembler(inputs[i], outputs[i], new X64Target(), new CoffWriter(), debug);

    bool *ok = new bool[n];
    std::vector<std::thread> threads;
    for (size_t i = 0; i < n; i++) {
        try {
            threads.push_back(std::thread(job, jobs[i], &ok[i]));
        } catch (const std::exception &) {
            /* no thread to be had: this file is assembled on the main thread instead */
            job(jobs[i], &ok[i]);
        }
    }
    for (size_t i = 0; i < threads.size(); i++)
        threads[i].join();

    int failed = 0;
    for (size_t i = 0; i < n; i++) {
        const std::vector<std::string> &e = jobs[i]->errors();
        for (size_t k = 0; k < e.size(); k++)
            fprintf(stderr, "%s: %s\n", inputs[i].c_str(), e[k].c_str());
        if (!ok[i]) failed++;
        delete jobs[i];
    }
    delete[] ok;
    return failed ? 1 : 0;
}
