// Foreign.cpp - 2026-12-25 - G. R. Akhtar
// Compiles the bridges, and the C and C++ sources that --with names, with the target's own compilers.
// ISO C++14.
#include "Foreign.h"
#include "Text.h"
#include "Tools.h"

#include <iostream>

namespace shalimar {

namespace {

bool endsWith(const std::string& text, const std::string& end) {
    return text.size() >= end.size() && text.compare(text.size() - end.size(), end.size(), end) == 0;
}

bool isCppSource(const std::string& path) { return endsWith(path, ".cpp") || endsWith(path, ".cc") || endsWith(path, ".cxx"); }

class Compiler {
public:
    Compiler(const Toolchain& toolchain, WorkFolder& work) : toolchain_(toolchain), work_(work) {}

    // Each answers the name its files have among the working ones, or nothing. A bridge has none when the function
    // is not what the program says it is.
    std::string bridge(const Bridge& bridge) {
        const std::string name = next();
        const std::string source = work_.file(name + ".cpp");
        if (!writeFile(source, bridge.text)) return "";
        return compile(true, source, bridge.folder, name) && takesNothing(bridge, name) ? name : "";
    }

    std::string source(const std::string& path) {
        const std::string name = next();
        return compile(isCppSource(path), path, folderOf(path), name) ? name : "";
    }

    std::string object(const std::string& name) {
        if (name.empty()) return "";
        const std::string object = work_.file(name + ".obj");
        return toolchain_.assemble(assembly(name), object) ? object : "";
    }

    std::string assembly(const std::string& name) { return work_.file(name + toolchain_.target().assembly); }

private:
    const Toolchain& toolchain_;
    WorkFolder&      work_;
    int              made_ = 0;

    std::string next() { return "foreign" + decimal(made_++); }

    bool compile(bool isCpp, const std::string& source, const std::string& folder, const std::string& name) {
        return toolchain_.compile(isCpp, source, folder, assembly(name));
    }

    // Each probe is a source in C90 that is compiled to see whether it can be.
    bool accepts(const std::string& text, const std::string& folder, const std::string& name, bool isShown) {
        const std::string source = work_.file(name + ".c");
        return writeFile(source, text) && toolchain_.accepts(false, source, folder, work_.file(name + ".c.out"), isShown);
    }

    bool takesNothing(const Bridge& bridge, const std::string& name) {
        for (const Probe& probe : bridge.probes) {
            if (!accepts(probe.right, bridge.folder, name, true)) return false;
            if (!accepts(probe.wrong, bridge.folder, name, false)) continue;
            std::cerr << probe.place << ":1: error: '" << probe.name
                      << "' is declared to take nothing, and the header does not say so: it has () where C90 needs (void)\n";
            return false;
        }
        return true;
    }
};

}

bool checkForeign(const Toolchain& toolchain, WorkFolder& work, const std::vector<Bridge>& bridges) {
    Compiler compiler(toolchain, work);
    for (const Bridge& bridge : bridges)
        if (compiler.bridge(bridge).empty()) return false;
    return true;
}

bool translateForeign(const Toolchain& toolchain, WorkFolder& work, const std::vector<Bridge>& bridges, std::vector<std::string>& assemblies) {
    Compiler compiler(toolchain, work);
    for (const Bridge& bridge : bridges) {
        const std::string name = compiler.bridge(bridge);
        if (name.empty()) return false;
        assemblies.push_back(compiler.assembly(name));
    }
    return true;
}

bool compileForeign(const Toolchain& toolchain, WorkFolder& work, const std::vector<Bridge>& bridges,
                    const std::vector<std::string>& libraries, std::vector<std::string>& objects) {
    Compiler compiler(toolchain, work);
    for (const Bridge& bridge : bridges) {
        objects.push_back(compiler.object(compiler.bridge(bridge)));
        if (objects.back().empty()) return false;
    }
    for (const std::string& path : libraries) {
        objects.push_back(isCppSource(path) || endsWith(path, ".c") ? compiler.object(compiler.source(path)) : path);
        if (objects.back().empty()) return false;
    }
    return true;
}

}
