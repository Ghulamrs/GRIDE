// Tools.h - 2026-12-25 - G. R. Akhtar
// Files by name, and the programs of a toolchain run on them.
// ISO C++14.
#pragma once

#include <string>
#include <vector>

namespace shalimar {

bool writeFile(const std::string& path, const std::string& text);

// Whether a path begins at the root of a disc rather than in the current folder.
bool isRooted(const std::string& path);

std::string currentFolder();

// The path from the root of the disc.
std::string wholePath(const std::string& path);

// A file there to be read, and no folder.
bool isFile(const std::string& path);

// The same for every way of naming one file, and different for two files.
std::string identityOf(const std::string& path);

std::string withoutExtension(const std::string& path);

// The name alone, without the folders before it.
std::string nameIn(const std::string& path);

// The folder a file is in, "." when its name has none.
std::string folderOf(const std::string& path);

// A program and what it is given, word for word: no shell reads them. A name without a folder is looked for on the PATH.
using Command = std::vector<std::string>;

// Runs a command; one that fails is shown on standard error.
bool run(const Command& command);

// Whether a command succeeds, without a word of what it says.
bool succeeds(const Command& command);

// Between the two, a signal that would end the compiler only keeps further commands from being run; the second obeys it.
void holdSignals();
void obeySignals();

}
