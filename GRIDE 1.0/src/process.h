#ifndef EDITOR_PROCESS_H
#define EDITOR_PROCESS_H

#include <atomic>
#include <cstddef>
#include <string>
#include <utility>
#include <vector>

namespace editor {

class Process {
public:
    Process();
    ~Process();

    bool start(const std::string& command);

    bool startOnConsole(const std::string& command);

    bool running() const { return running_; }

    // One line at a time, whichever thread says it: a debugged program's input may be said while a move waits.
    bool say(const std::string& line);

    std::string readUntil(const std::string& marker, bool* found = 0,
                          int timeoutMs = 30000);
    // What comes within timeoutMs, up to the marker when it comes (found); else only the lines that have ended,
    // the rest kept for the next read - so an answer can be read a little at a time.
    std::string readLines(const std::string& marker, bool* found, int timeoutMs);

    void stop();

    // Two more ways to start, each taking the child into a group of its own (a job on Windows) so
    // kill() ends it and whatever it started: a command whose output is kept, with no input and
    // its two streams as one; and a program a person talks to, with a real input. README.md, "Input".
    // On Windows a command is one program and its quoted arguments, started in directory when one
    // is named - there is no cmd (runCaptured runs a line's "cd" and "&&" itself); elsewhere a shell line.
    // `environment`: variables added to this process's own for the child, a name already there replaced -
    // a step of compile.dll's plan carries its own (block.cpp), and nothing of this process changes.
    bool startCaptured(const std::string& command, const std::string& directory = std::string(),
                       const std::vector<std::pair<std::string, std::string> >* environment = 0);
    bool startInteractive(const std::string& command);

    // Bytes to an interactive child's input, as they are; the end of that input.
    bool send(const char* bytes, size_t size);
    void closeInput();

    // Appends what came next: 1 something (*isStderr: from where), 0 nothing in time, -1 all closed.
    int readAny(std::string& into, bool* isStderr, int timeoutMs);

    // Whether the child has ended, and how, without waiting for it.
    bool ended(int* status);
    // Waits, lets go of all it held, and answers the exit code, or 128 and the signal that ended it.
    int finish();
    // Ends the child and its group at once; safe from another thread while one reads.
    void kill();
    bool killed() const { return killed_.load(); }

private:
    bool startOnPseudoConsole(const std::string& command);

    Process(const Process&);
    Process& operator=(const Process&);

    struct Held;
    Held* held_;

    bool running_;
    std::atomic<bool> killed_;
    std::string pending_;
};

}

#endif
