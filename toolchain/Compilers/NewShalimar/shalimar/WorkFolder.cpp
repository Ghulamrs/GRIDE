// WorkFolder.cpp - 2026-12-26 - G. R. Akhtar
// A folder is taken by making it, which only one build can do. A name already there is passed over, unless
// a build left it that is over: that is known by its file 'owner', which no running program holds any more.
// ISO C++14.
#include "WorkFolder.h"
#include "Text.h"
#include "Tools.h"

#include <cerrno>
#include <cstdlib>
#include <fstream>
#ifdef _WIN32
#include <direct.h>
#else
#include <fcntl.h>
#include <sys/stat.h>
#include <unistd.h>
#endif

namespace shalimar {

namespace {

const long kMostFolders = 100000;
const char* const kOwner = "/owner";
const char* const kClaimed = "/claimed";

#ifdef _WIN32
bool makeFolder(const std::string& path) { return _mkdir(path.c_str()) == 0; }
void removeFolder(const std::string& path) { _rmdir(path.c_str()); }
const char* const kVariables[] = {"TEMP", "TMP"};
const char* const kUsual = ".";

// Windows renames no file that a program has open, so the renaming itself asks.
bool isHeld(const std::string&) { return false; }
std::FILE* held(const std::string& path) { return std::fopen(path.c_str(), "w"); }
#else
bool makeFolder(const std::string& path) { return mkdir(path.c_str(), 0700) == 0; }
void removeFolder(const std::string& path) { rmdir(path.c_str()); }
const char* const kVariables[] = {"TMPDIR"};
const char* const kUsual = "/tmp";

// A lock lasts as long as the program that set it.
bool isHeld(const std::string& path) {
    const int file = open(path.c_str(), O_RDWR | O_CLOEXEC);
    if (file < 0) return true;
    struct flock lock = {};
    lock.l_type = F_WRLCK;
    const bool isLocked = fcntl(file, F_GETLK, &lock) != 0 || lock.l_type != F_UNLCK;
    close(file);
    return isLocked;
}

// The file gets its name only once it is locked.
std::FILE* held(const std::string& path) {
    const std::string unnamed = path + ".new";
    std::FILE* const file = std::fopen(unnamed.c_str(), "w");
    struct flock lock = {};
    lock.l_type = F_WRLCK;
    if (file && fcntl(fileno(file), F_SETLK, &lock) == 0 && std::rename(unnamed.c_str(), path.c_str()) == 0) return file;
    if (file) std::fclose(file);
    std::remove(unnamed.c_str());
    return nullptr;
}
#endif

bool isPlain(const std::string& name) { return !name.empty() && name != ".." && name.find_first_of("/\\") == std::string::npos; }

// Removes the files a build listed that ended without removing them, and its folder if that empties it.
void clear(const std::string& folder) {
    const std::string owner = folder + kOwner, claimed = folder + kClaimed;
    if (isHeld(owner) || std::rename(owner.c_str(), claimed.c_str()) != 0) return;
    if (isHeld(claimed)) {
        std::rename(claimed.c_str(), owner.c_str());
        return;
    }
    std::ifstream names(claimed.c_str());
    std::string name;
    while (std::getline(names, name))
        if (isPlain(name)) std::remove((folder + "/" + name).c_str());
    names.close();
    std::remove(claimed.c_str());
    removeFolder(folder);
}

std::string temporaryFolder() {
    for (const char* variable : kVariables) {
        const char* const value = std::getenv(variable);
        if (value && *value) return value;
    }
    return kUsual;
}

}

WorkFolder::WorkFolder() {
    holdSignals();
    const std::string base = temporaryFolder() + "/shalimar-";
    for (long number = 0; number < kMostFolders && path_.empty(); ++number) {
        const std::string path = base + decimal(number);
        if (!makeFolder(path)) {
            if (errno != EEXIST) return;
            clear(path);
            if (!makeFolder(path)) continue;
        }
        owner_ = held(path + kOwner);
        if (!owner_) {
            removeFolder(path);
            return;
        }
        path_ = path;
    }
}

WorkFolder::~WorkFolder() {
    for (const std::string& path : files_) std::remove(path.c_str());
    if (owner_) std::fclose(owner_);
    if (isMade()) std::remove((path_ + kOwner).c_str());
    if (isMade()) removeFolder(path_);
    obeySignals();
}

std::string WorkFolder::file(const std::string& name) {
    const std::string path = path_ + "/" + name;
    files_.push_back(path);
    if (owner_) {
        std::fputs((name + "\n").c_str(), owner_);
        std::fflush(owner_);
    }
    return path;
}

}
