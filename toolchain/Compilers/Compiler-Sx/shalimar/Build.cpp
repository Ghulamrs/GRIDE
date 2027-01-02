// Build.cpp - 2026-12-23 - G. R. Akhtar
// From assembly text to a program, with the target's tools.
// ISO C++14.
#include "Build.h"
#include "Foreign.h"
#include "Name.h"
#include "Tools.h"
#include "Text.h"
#include "WorkFolder.h"

#include <fstream>
#include <iostream>
#include <iterator>

namespace shalimar {

namespace {

bool writeAssembly(const std::string& path, const std::string& assembly) {
    if (writeFile(path, assembly)) return true;
    std::cerr << SX_NAME ": cannot write " << path << "\n";
    return false;
}

bool isReady(const WorkFolder& work) {
    if (work.isMade()) return true;
    std::cerr << SX_NAME ": cannot make a folder for the working files where the system keeps temporary ones\n";
    return false;
}

const char* endingOf(BuildRequest::Result result, const Target& target) {
    return result == BuildRequest::Assembly ? target.assembly : result == BuildRequest::Object ? target.object : target.program;
}

// The object alone would call a bridge that nobody has compiled, and so checked.
bool standsAlone(const BuildRequest& request) {
    if (request.result != BuildRequest::Object || request.bridges.empty()) return true;
    std::cerr << SX_NAME ": '" << request.bridges[0].function << "' comes from C or C++, and a call to it is checked as the program"
                 " is built - leave out -c, or ask for the assembly with -S\n";
    return false;
}

const char* const kBridgeMark = "a bridge that shalimar wrote: the checked call of ";
const char* const kBridgeNamed = "bridge ";

bool isOurs(const std::string& path, const std::string& mark) {
    std::ifstream in(path.c_str(), std::ios::binary);
    std::string start(mark.size(), '\0');
    return in.read(&start[0], static_cast<std::streamsize>(start.size())) && start == mark;
}

// The assembly of a program that calls C or C++ is nothing without its bridges. Each is checked as it is made, and
// only then written: in a file beside the program's that the program's first lines name, one line for each.
bool writeWithBridges(const BuildRequest& request, const Toolchain& toolchain, const std::string& output, const std::string& assembly) {
    WorkFolder work;
    std::vector<std::string> made;
    if (!isReady(work) || !translateForeign(toolchain, work, request.bridges, made)) return false;

    const Target& target = toolchain.target();
    const std::string mark = std::string(target.comment) + kBridgeMark;
    const std::string stem = withoutExtension(output);
    const std::string ending = stem == output ? target.assembly : output.substr(stem.size());
    std::vector<std::string> paths, texts;
    std::string named;
    for (std::vector<std::string>::size_type i = 0; i < made.size(); ++i) {
        paths.push_back(stem + ".bridge" + decimal(static_cast<std::int64_t>(i)) + ending);
        if (isFile(paths[i]) && !isOurs(paths[i], mark)) {
            std::cerr << SX_NAME ": " << paths[i] << " is where a bridge is to be written, and is no bridge - nothing was written\n";
            return false;
        }
        std::ifstream in(made[i].c_str(), std::ios::binary);
        texts.push_back(mark + request.bridges[i].function + "\n" + std::string(std::istreambuf_iterator<char>(in), std::istreambuf_iterator<char>()));
        named += target.comment + (kBridgeNamed + nameIn(paths[i])) + "\n";
    }
    for (std::vector<std::string>::size_type i = 0; i < paths.size(); ++i)
        if (!writeAssembly(paths[i], texts[i])) return false;
    return writeAssembly(output, named + assembly);
}

}

int check(const std::vector<Bridge>& bridges, const Toolchain& toolchain) {
    if (bridges.empty()) return 0;
    WorkFolder work;
    return isReady(work) && checkForeign(toolchain, work, bridges) ? 0 : 2;
}

int build(const BuildRequest& request, const Toolchain& toolchain, const std::string& assembly) {
    const Target& target = toolchain.target();
    const std::string output = request.output.empty() ? withoutExtension(request.input) + endingOf(request.result, target) : request.output;
    if (!standsAlone(request)) return 2;
    if (request.result == BuildRequest::Assembly && !request.bridges.empty()) return writeWithBridges(request, toolchain, output, assembly) ? 0 : 2;
    if (request.result == BuildRequest::Assembly) return writeAssembly(output, assembly) ? 0 : 2;

    WorkFolder work;
    if (!isReady(work)) return 2;
    const std::string text = work.file(std::string("program") + target.assembly);
    if (request.result == BuildRequest::Object) return writeAssembly(text, assembly) && toolchain.assemble(text, output) ? 0 : 2;

    std::vector<std::string> objects(1, work.file("program.obj"));
    const bool built = writeAssembly(text, assembly) && toolchain.assemble(text, objects[0]) &&
                       compileForeign(toolchain, work, request.bridges, request.libraries, objects) &&
                       toolchain.link(objects, output, work);
    return built ? 0 : 2;
}

}
