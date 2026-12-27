// main.cpp - 2026-12-23 - G. R. Akhtar
// The command line. A program is read, parsed, checked, turned into the
// intermediate representation and then assembly, assembled and linked.
// ISO C++14.
#include "BackEnd.h"
#include "Bridge.h"
#include "Build.h"
#include "Diag.h"
#include "Include.h"
#include "IrGen.h"
#include "Libraries.h"
#include "Lower.h"
#include "Optimizer.h"
#include "Prelude.h"
#include "Parser.h"
#include "Sema.h"
#include "Target.h"
#include "Toolchain.h"
#include "Tools.h"
#include "../runtime/ShalimarVersion.h"

#include <iostream>

using namespace shalimar;

namespace {

struct Options {
    std::vector<std::string> inputs;   // the program, and its library files
    std::string output;
    std::string target = hostTarget().name;
    ToolPlaces  places;
    Debugging   debugging;
    std::vector<std::string> libraries;
    bool        checkOnly = false;
    bool        printIr = false;
    bool        printBridge = false;
    bool        askedVersion = false;
    bool        askedHelp = false;
    int         level = 0;   // of optimization
    BuildRequest::Result result = BuildRequest::Program;
};

void usage(std::ostream& out) {
    out << "usage: shalimar [options] <file> [library files]\n"
           "  -o <path>          the program, or what -S or -c writes\n"
           "  -S                 stop at the assembly text\n"
           "  -c                 stop at the object file\n"
           "  -g                 tell a debugger the lines, functions and variables\n"
           "  --debug            link the runtime that GRIDE's debugger stops, line by line, where SHM_DEBUG=1 is set\n"
           "  --check            check the program and stop\n"
           "  --ir               print the intermediate representation and stop\n"
           "  --target=<name>    " << targetNames() << "; this machine's by default\n"
           "  --bridge           print the C and C++ written for functions declared with uses, and stop\n"
           "  --with=<path>      a C or C++ source, an object or a library holding functions declared with uses\n"
           "  --toolchain=<dir>  GRIDE's masm, link, asm6x, lnk6x and lib/<target>/, when not beside the compiler\n"
           "  --runtime=<path>   the runtime library for Linux or macOS, when not lib/shmrt-<target>.a beside the compiler\n"
           "  --version          print the compiler's version and stop\n"
           "  -O0 -O1 -O2        how far the program is optimized: not at all, as far as makes it smaller too, or\n"
           "                     for speed alone. With -g or --debug it is not: a debugger follows it as written\n"
           "  -masm=masm, --no-search and -nologo are taken for GRIDE's sake, and change nothing\n";
}

// GRIDE knows its programs by a first line of this form.
int version() {
    std::cout << "shalimar " SHALIMAR_VERSION " - the Shalimar language compiler\n\xC2\xA9" "2026 G. R. Akhtar\n";
    return 0;
}

// What GRIDE's present compiler takes and this one has no choice in: it has one spelling of MASM, looks for no
// files by itself, and prints no banner.
bool isMoot(const std::string& argument) {
    for (const char* moot : {"-masm=masm", "--no-search", "-nologo"})
        if (argument == moot) return true;
    return false;
}

bool startsWith(const std::string& text, const char* prefix, std::string& rest) {
    const std::string start = prefix;
    if (text.compare(0, start.size(), start) != 0) return false;
    rest = text.substr(start.size());
    return true;
}

bool parse(int argc, char** argv, Options& options) {
    std::string library;
    for (int i = 1; i < argc; ++i) {
        const std::string argument = argv[i];
        if (argument == "-o" && i + 1 < argc) options.output = argv[++i];
        else if (argument == "-S") options.result = BuildRequest::Assembly;
        else if (argument == "-c") options.result = BuildRequest::Object;
        else if (argument == "-g") options.debugging.information = true;
        else if (argument == "--debug") options.debugging.runtime = true;
        else if (argument == "--version") options.askedVersion = true;
        else if (argument == "--help") options.askedHelp = true;
        else if (argument == "-O0" || argument == "-O1" || argument == "-O2") options.level = argument[2] - '0';
        else if (isMoot(argument)) continue;
        else if (argument == "--check") options.checkOnly = true;
        else if (argument == "--bridge") options.printBridge = true;
        else if (argument == "--ir") options.printIr = true;
        else if (startsWith(argument, "--target=", options.target)) continue;
        else if (startsWith(argument, "--runtime=", options.places.runtime)) continue;
        else if (startsWith(argument, "--toolchain=", options.places.named)) continue;
        else if (startsWith(argument, "--with=", library)) options.libraries.push_back(library);
        else if (!argument.empty() && argument[0] == '-') {
            std::cerr << "shalimar: unknown option " << argument << "\n";
            return false;
        }
        else options.inputs.push_back(argument);
    }
    return options.askedVersion || options.askedHelp || !options.inputs.empty();
}

}

int main(int argc, char** argv) {
    Options options;
    if (!parse(argc, argv, options)) {
        usage(std::cerr);
        return 2;
    }
    if (options.askedVersion) return version();
    if (options.askedHelp) {
        usage(std::cout);
        return 0;
    }
    options.places.compiler = folderOf(argv[0]);
    const Target* const target = findTarget(options.target);
    if (!target) {
        std::cerr << "shalimar: unknown target " << options.target << "\n";
        return 2;
    }

    Source source;
    Diagnostics diagnostics;
    diagnostics.setSource(source);
    const std::string unread = loadSource(options.inputs, source, diagnostics);
    if (!unread.empty()) {
        std::cerr << "shalimar: cannot read " << unread << "\n";
        return 2;
    }

    Arena arena;
    Program program;
    std::vector<ForeignFunction> foreign;

    if (!diagnostics.hasErrors()) {
        const LexResult lexed = tokenize(source.text());
        if (lexed.failed) {
            diagnostics.error(lexed.errorLine, lexed.errorCol, lexed.error);
        } else if (Parser(lexed.tokens, diagnostics, arena).parse(program)) {
            for (const std::string& library : leaveOutUncalled(program, source)) std::cerr << "shalimar: also compiled " << library << "\n";
            addPrelude(program, diagnostics, arena);
            foreign = Sema(diagnostics, arena, *target).check(program);
        }
    }

    std::cout << diagnostics.text() << std::flush;
    if (diagnostics.hasErrors()) return 1;
    const std::vector<Bridge> bridges = writeBridges(foreign, source);
    const Toolchain toolchain(*target, options.places, options.debugging);
    if (options.checkOnly) return check(bridges, toolchain);
    if (options.printBridge) {
        for (const Bridge& bridge : bridges) std::cout << "// ---- " << bridge.function << "\n" << bridge.text;
        return 0;
    }

    IrModule module;
    IrGen(*target).run(program, source, module);
    module.folder = currentFolder();
    // A program for a debugger is compiled as it is written, whatever level was asked for.
    const bool isDebugged = options.debugging.information || options.debugging.runtime;
    const bool isOptimized = options.level > 0 && !isDebugged && hasFastEmitter(*target);
    if (isOptimized) {
        module = withStack(module, target->stack);
        optimize(module, *target, options.level);
    }
    if (options.printIr) {
        std::cout << module.text();
        return 0;
    }
    BuildRequest request;
    request.input = options.inputs[0];
    request.output = options.output;
    request.result = options.result;
    request.libraries = options.libraries;
    request.bridges = bridges;
    return build(request, toolchain, emitAssembly(module, *target, options.debugging.information, isOptimized));
}
