// Tools.cpp - 2026-12-25 - G. R. Akhtar
// Files by name, and the programs of a toolchain run on them.
// ISO C++14.
#include "Tools.h"
#include "Name.h"

#include <cerrno>
#include <csignal>
#include <cstdlib>
#include <fstream>
#include <iostream>
#include <sys/stat.h>
#ifdef _WIN32
#include <direct.h>
#else
#include <fcntl.h>
#include <spawn.h>
#include <sys/wait.h>
#include <unistd.h>

extern "C" char** environ;
#endif

namespace shalimar {

namespace {

const int kNotStarted = -1;

const int kSignals[] = {SIGINT, SIGTERM,
#ifdef SIGHUP
                        SIGHUP,
#endif
#ifdef SIGPIPE
                        SIGPIPE,
#endif
};
volatile std::sig_atomic_t heldSignal = 0;

extern "C" void hold(int signal) { heldSignal = signal; }

bool exists(const std::string& path) { return std::ifstream(path.c_str()).good(); }

#ifdef _WIN32
// GRIDE's runtime starts a program through cmd alone, which puts a variable's value for %NAME% even between quotes.
// A ^ ends that, and only outside them.
std::string word(const std::string& text) {
    std::string out = "\"";
    for (char c : text) out += c == '%' ? "\"^%\"" : std::string(1, c);
    return out + "\"";
}

// cmd takes the first and last quotes off a command line, so it is given a pair to take.
int status(const Command& command, const std::string& line, bool isQuiet) {
    return command.empty() ? kNotStarted : std::system(("\"" + line + (isQuiet ? " > nul 2>&1" : "") + "\"").c_str());
}
#else
// Only for showing a command: nothing here reads it again.
std::string word(const std::string& text) {
    if (!text.empty() && text.find_first_not_of("abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789_+-=:,./@") == std::string::npos) return text;
    std::string out = "'";
    for (char c : text) out += c == '\'' ? "'\\''" : std::string(1, c);
    return out + "'";
}

int status(const Command& command, const std::string&, bool isQuiet) {
    std::vector<char*> words;
    for (const std::string& each : command) words.push_back(const_cast<char*>(each.c_str()));
    words.push_back(nullptr);

    posix_spawn_file_actions_t actions;
    if (command.empty() || posix_spawn_file_actions_init(&actions) != 0) return kNotStarted;
    if (isQuiet) {
        posix_spawn_file_actions_addopen(&actions, STDOUT_FILENO, "/dev/null", O_WRONLY, 0);
        posix_spawn_file_actions_adddup2(&actions, STDOUT_FILENO, STDERR_FILENO);
    }
    pid_t child = 0;
    int ended = kNotStarted;
    if (posix_spawnp(&child, words[0], &actions, nullptr, words.data(), environ) == 0)
        while (waitpid(child, &ended, 0) == -1 && errno == EINTR) {}
    posix_spawn_file_actions_destroy(&actions);
    return ended;
}
#endif

std::string shown(const Command& command) {
    std::string line;
    for (const std::string& each : command) line += (line.empty() ? "" : " ") + word(each);
    return line;
}

}

bool isRooted(const std::string& path) {
    const bool hasDrive = path.size() > 1 && path[1] == ':';
    return hasDrive || (!path.empty() && (path[0] == '/' || path[0] == '\\'));
}

std::string currentFolder() {
    char folder[4096];
#ifdef _WIN32
    return _getcwd(folder, sizeof folder) ? folder : ".";
#else
    return getcwd(folder, sizeof folder) ? folder : ".";
#endif
}

std::string wholePath(const std::string& path) { return isRooted(path) ? path : currentFolder() + "/" + path; }

bool isFile(const std::string& path) {
    struct stat found;
    return stat(path.c_str(), &found) == 0 && (found.st_mode & S_IFMT) != S_IFDIR && exists(path);
}

#ifdef _WIN32
// Windows takes either slash and either case, and drops "." and "name/..".
std::string identityOf(const std::string& path) {
    const std::string whole = wholePath(path);

    std::vector<std::string> names;
    std::string::size_type at = 0;
    while (at <= whole.size()) {
        std::string::size_type end = whole.find_first_of("/\\", at);
        if (end == std::string::npos) end = whole.size();
        const std::string name = whole.substr(at, end - at);
        at = end + 1;
        if (name == ".." && !names.empty()) names.pop_back();
        else if (!name.empty() && name != ".") names.push_back(name);
    }
    std::string spelled;
    for (const std::string& name : names) spelled += "/" + name;
    for (char& c : spelled)
        if (c >= 'A' && c <= 'Z') c = static_cast<char>(c - 'A' + 'a');
    return spelled;
}
#else
std::string identityOf(const std::string& path) {
    struct stat found;
    if (stat(path.c_str(), &found) != 0) return path;
    return std::to_string(found.st_dev) + ":" + std::to_string(found.st_ino);
}
#endif

bool writeFile(const std::string& path, const std::string& text) {
    std::ofstream out(path.c_str(), std::ios::binary);
    out << text;
    return out.good();
}

std::string nameIn(const std::string& path) {
    const std::string::size_type slash = path.find_last_of("/\\");
    return slash == std::string::npos ? path : path.substr(slash + 1);
}

std::string withoutExtension(const std::string& path) {
    const std::string::size_type dot = path.rfind('.');
    const std::string::size_type slash = path.find_last_of("/\\");
    const bool hasExtension = dot != std::string::npos && (slash == std::string::npos || dot > slash);
    return hasExtension ? path.substr(0, dot) : path;
}

std::string folderOf(const std::string& path) {
    const std::string::size_type slash = path.find_last_of("/\\");
    return slash == std::string::npos ? "." : path.substr(0, slash);
}

bool run(const Command& command) {
    const std::string line = shown(command);
    const int ended = heldSignal ? kNotStarted : status(command, line, false);
    if (ended == 0) return true;
    if (heldSignal) return false;
    std::cerr << SX_NAME ": " << (ended == kNotStarted && !command.empty() ? "cannot start " + command[0] : "a build step failed")
              << " - the command was:\n  " << line << "\n";
    return false;
}

bool succeeds(const Command& command) { return !heldSignal && status(command, shown(command), true) == 0; }

void holdSignals() {
    for (int each : kSignals)
        if (std::signal(each, hold) == SIG_IGN) std::signal(each, SIG_IGN);
}

void obeySignals() {
    for (int each : kSignals)
        if (std::signal(each, SIG_DFL) == SIG_IGN) std::signal(each, SIG_IGN);
    if (heldSignal) std::raise(heldSignal);
}

}
