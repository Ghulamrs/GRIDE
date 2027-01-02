// A project that names sx keeps it: White reads the word, holds it as a compiler of its own, writes it back as it
// was, and builds the project's Shalimar files with sx.exe; shalimar and auto are as they were.
//   sx-word <an empty folder>
#include <cstdio>
#include <string>
#include "path.h"
#include "project.h"
#include "toolchain.h"
using namespace editor;
static int checks = 0, failed = 0;
static void check(bool ok, const std::string& what) { ++checks; if (!ok) ++failed; std::printf("%s  %s\n", ok ? "ok  " : "FAIL", what.c_str()); }
static std::string slurp(const std::string& f) { std::string t; FILE* in = std::fopen(f.c_str(), "rb"); if (!in) return t; char b[4096]; size_t n; while ((n = std::fread(b, 1, sizeof b, in)) > 0) t.append(b, n); std::fclose(in); return t; }
static void spill(const std::string& f, const std::string& text) { FILE* out = std::fopen(f.c_str(), "wb"); if (out) { std::fwrite(text.data(), 1, text.size(), out); std::fclose(out); } }

static void keeps(const std::string& dir, const std::string& word, ToolchainKind kind) {
    const std::string pro = dir + "/" + word + ".pro";
    spill(pro, "{\n  \"name\": \"" + word + "\",\n  \"toolchain\": \"" + word + "\",\n  \"groups\": {\n    \"Sources\": [\n      \"frames.shl\"\n    ]\n  }\n}\n");
    Project project;
    std::string error;
    check(project.load(pro, error), word + ": loads " + error);
    check(project.toolchain() == kind, word + ": is held as itself");
    check(project.save(error), word + ": saves " + error);
    check(slurp(pro).find("\"toolchain\": \"" + word + "\"") != std::string::npos, word + ": is written back as it was");
}

int main(int argc, char** argv) {
    if (argc < 2) return 2;
    spill(std::string(argv[1]) + "/frames.shl", "main() : int = { return 0 }\n");
    keeps(argv[1], "sx", ToolSx);
    keeps(argv[1], "shalimar", ToolShc);
    keeps(argv[1], "auto", ToolAuto);

    check(toolchainFrom("sx") == ToolSx && toolchainWord(ToolSx) == std::string("sx"), "the word and the kind agree");
    check(isShalimar(ToolSx) && isShalimar(ToolShc) && !isShalimar(ToolCc1) && !isShalimar(ToolAuto), "sx and shalimar, and no other, compile Shalimar");
    check(canCompile(ToolSx, LangShalimar) && !canCompile(ToolSx, LangC) && !canCompile(ToolSx, LangCpp), "sx takes Shalimar and nothing else");
    Toolchain tool;
    check(std::string(programOf(tool, ToolSx)).find("sx.exe") != std::string::npos, "sx runs sx.exe");
    std::printf("sx-word: %d checks, %d failed\n", checks, failed);
    return failed ? 1 : 0;
}
