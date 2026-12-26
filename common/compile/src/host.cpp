// host.cpp - this machine: the only file of the block that calls the operating system. The planner never
// includes it; it reaches files and the environment through the two interfaces these objects implement.
#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include <windows.h>

#include <cctype>
#include <cstdio>

#include "../gride_compile.h"
#include "context.h"
#include "text.h"

namespace gride { namespace compile {

namespace {

std::wstring wide(const std::string &s) {
    if (s.empty()) return std::wstring();
    int n = MultiByteToWideChar(CP_UTF8, 0, s.data(), static_cast<int>(s.size()), 0, 0);
    std::wstring w(static_cast<size_t>(n), L'\0');
    MultiByteToWideChar(CP_UTF8, 0, s.data(), static_cast<int>(s.size()), &w[0], n);
    return w;
}

std::string narrow(const std::wstring &w) {
    if (w.empty()) return std::string();
    int n = WideCharToMultiByte(CP_UTF8, 0, w.data(), static_cast<int>(w.size()), 0, 0, 0, 0);
    std::string s(static_cast<size_t>(n), '\0');
    WideCharToMultiByte(CP_UTF8, 0, w.data(), static_cast<int>(w.size()), &s[0], n, 0, 0);
    return s;
}

void makeFolders(const std::string &folder) {
    if (folder.empty()) return;
    DWORD a = GetFileAttributesW(wide(folder).c_str());
    if (a != INVALID_FILE_ATTRIBUTES) return;
    makeFolders(parent(folder));
    CreateDirectoryW(wide(folder).c_str(), 0);
}

struct SystemFiles : FileSystem {
    bool isFile(const std::string &path) {
        DWORD a = GetFileAttributesW(wide(path).c_str());
        return a != INVALID_FILE_ATTRIBUTES && !(a & FILE_ATTRIBUTE_DIRECTORY);
    }
    bool isDirectory(const std::string &path) {
        DWORD a = GetFileAttributesW(wide(path).c_str());
        return a != INVALID_FILE_ATTRIBUTES && (a & FILE_ATTRIBUTE_DIRECTORY);
    }
    bool read(const std::string &path, std::string &bytes) {
        FILE *in = _wfopen(wide(path).c_str(), L"rb");
        if (!in) return false;
        bytes.clear();
        char buffer[65536];
        for (size_t n; (n = fread(buffer, 1, sizeof buffer, in)) > 0;) bytes.append(buffer, n);
        fclose(in);
        return true;
    }
    bool write(const std::string &path, const std::string &bytes) {
        makeFolders(parent(path));
        FILE *out = _wfopen(wide(path).c_str(), L"wb");
        if (!out) return false;
        bool ok = bytes.empty() || fwrite(bytes.data(), 1, bytes.size(), out) == bytes.size();
        return fclose(out) == 0 && ok;
    }
    long long modified(const std::string &path) {
        WIN32_FILE_ATTRIBUTE_DATA d;
        if (!GetFileAttributesExW(wide(path).c_str(), GetFileExInfoStandard, &d)) return 0;
        return (static_cast<long long>(d.ftLastWriteTime.dwHighDateTime) << 32) | d.ftLastWriteTime.dwLowDateTime;
    }
    std::vector<std::string> list(const std::string &folder) {
        std::vector<std::string> r;
        WIN32_FIND_DATAW f;
        HANDLE h = FindFirstFileW(wide(folder + "\\*").c_str(), &f);
        if (h == INVALID_HANDLE_VALUE) return r;
        do {
            std::string name = narrow(f.cFileName);
            if (name == "." || name == "..") continue;
            r.push_back(f.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY ? name + "\\" : name);
        } while (FindNextFileW(h, &f));
        FindClose(h);
        return r;
    }
    bool remove(const std::string &path) { return DeleteFileW(wide(path).c_str()) != 0; }
    bool move(const std::string &from, const std::string &to) {
        return MoveFileExW(wide(from).c_str(), wide(to).c_str(), MOVEFILE_REPLACE_EXISTING) != 0;
    }
};

// A tool asked for its version (1.18): the first line it prints. The pipe is read only once the tool has ended, and only
// what is there, so a tool that hangs, asks something or starts another cannot hold the planner.
std::string firstLineOf(const std::string &program, const std::string &arguments) {
    SECURITY_ATTRIBUTES inherit = { sizeof inherit, 0, TRUE };
    HANDLE out = 0, in = 0;
    if (!CreatePipe(&out, &in, &inherit, 1 << 16)) return std::string();
    SetHandleInformation(out, HANDLE_FLAG_INHERIT, 0);
    HANDLE nothing = CreateFileW(L"NUL", GENERIC_READ, FILE_SHARE_READ | FILE_SHARE_WRITE, &inherit, OPEN_EXISTING, 0, 0);
    STARTUPINFOW s = { sizeof s };
    s.dwFlags = STARTF_USESTDHANDLES;
    s.hStdInput = nothing;
    s.hStdOutput = in;
    s.hStdError = in;
    PROCESS_INFORMATION p;
    std::wstring line = wide("\"" + program + "\" " + arguments);
    std::string text;
    if (CreateProcessW(wide(program).c_str(), &line[0], 0, 0, TRUE, CREATE_NO_WINDOW, 0, 0, &s, &p)) {
        if (WaitForSingleObject(p.hProcess, 3000) != WAIT_OBJECT_0) TerminateProcess(p.hProcess, 1);
        char buffer[1024];
        DWORD there = 0, got = 0;
        if (PeekNamedPipe(out, 0, 0, 0, &there, 0) && there > 0 && ReadFile(out, buffer, sizeof buffer, &got, 0)) text.assign(buffer, got);
        CloseHandle(p.hThread);
        CloseHandle(p.hProcess);
    }
    if (nothing != INVALID_HANDLE_VALUE) CloseHandle(nothing);
    CloseHandle(in);
    CloseHandle(out);
    size_t end = text.find_first_of("\r\n");
    return end == std::string::npos ? text : text.substr(0, end);
}

// All that a tool prints, read as it is printed: more than a pipe holds would stop the tool otherwise.
bool outputOf(const std::string &program, const std::vector<std::string> &arguments, const std::string &folder, std::string &text) {
    SECURITY_ATTRIBUTES inherit = { sizeof inherit, 0, TRUE };
    HANDLE out = 0, in = 0;
    if (!CreatePipe(&out, &in, &inherit, 1 << 16)) return false;
    SetHandleInformation(out, HANDLE_FLAG_INHERIT, 0);
    HANDLE nothing = CreateFileW(L"NUL", GENERIC_READ | GENERIC_WRITE, FILE_SHARE_READ | FILE_SHARE_WRITE, &inherit, OPEN_EXISTING, 0, 0);
    STARTUPINFOW s = { sizeof s };
    s.dwFlags = STARTF_USESTDHANDLES;
    s.hStdInput = nothing;
    s.hStdOutput = in;
    s.hStdError = nothing;
    PROCESS_INFORMATION p;
    std::wstring line = wide(commandLine(program, arguments)), where = wide(folder);
    bool done = false;
    if (CreateProcessW(wide(program).c_str(), &line[0], 0, 0, TRUE, CREATE_NO_WINDOW, 0, where.empty() ? 0 : where.c_str(), &s, &p)) {
        const ULONGLONG began = GetTickCount64();
        for (bool ended = false;;) {
            char buffer[65536];
            DWORD there = 0, got = 0;
            while (PeekNamedPipe(out, 0, 0, 0, &there, 0) && there > 0 && ReadFile(out, buffer, sizeof buffer, &got, 0) && got > 0) text.append(buffer, got);
            if (ended) break;
            ended = WaitForSingleObject(p.hProcess, 10) == WAIT_OBJECT_0;
            if (!ended && GetTickCount64() - began > 10000) { TerminateProcess(p.hProcess, 1); break; }
        }
        DWORD status = 1;
        done = GetExitCodeProcess(p.hProcess, &status) && status == 0;
        CloseHandle(p.hThread);
        CloseHandle(p.hProcess);
    }
    if (nothing != INVALID_HANDLE_VALUE) CloseHandle(nothing);
    CloseHandle(in);
    CloseHandle(out);
    return done;
}

struct SystemEnvironment : Environment {
    SRWLOCK lock;
    std::map<std::string, std::pair<long long, std::string> > versions;      // program and arguments -> the file's time, its line
    SystemEnvironment() { InitializeSRWLock(&lock); }
    std::string versionLine(const std::string &program, const std::string &arguments) {
        const std::string key = lower(program) + "\n" + arguments;
        const long long time = systemFileSystem().modified(program);
        AcquireSRWLockExclusive(&lock);
        std::pair<long long, std::string> &known = versions[key];
        if (known.first != time) { known.second = firstLineOf(program, arguments); known.first = time; }
        std::string line = known.second;
        ReleaseSRWLockExclusive(&lock);
        return line;
    }
    bool output(const std::string &program, const std::vector<std::string> &arguments, const std::string &folder, std::string &text) {
        return outputOf(program, arguments, folder, text);
    }
    std::string variable(const std::string &name) {
        std::wstring n = wide(name);
        DWORD size = GetEnvironmentVariableW(n.c_str(), 0, 0);
        if (size == 0) return std::string();
        std::wstring value(size, L'\0');
        DWORD got = GetEnvironmentVariableW(n.c_str(), &value[0], size);
        value.resize(got);
        return narrow(value);
    }
    std::string registry(const std::string &key, const std::string &value) {
        wchar_t buffer[1024];
        DWORD size = sizeof buffer;
        if (RegGetValueW(HKEY_LOCAL_MACHINE, wide(key).c_str(), wide(value).c_str(), RRF_RT_REG_SZ, 0, buffer, &size) != ERROR_SUCCESS)
            return std::string();
        return narrow(buffer);
    }
};

}

// **The definitions the block carries** (1.20): toolchain.json and compatibility.json as they were when this program
// was built, in the program itself - its resource script names the two files of common\ (compile.rc), so they are
// always the files of that build and no second copy is kept by hand. The module asked is the one this code is in:
// compile.dll, or the tests' own program. "toolchain.json" is the resource TOOLCHAIN_JSON.
std::string builtIn(const std::string &name) {
    static const char here = 0;
    HMODULE module = 0;
    if (!GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS | GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,
                            reinterpret_cast<LPCWSTR>(&here), &module)) return std::string();
    std::string id = name;
    for (size_t i = 0; i < id.size(); ++i) id[i] = id[i] == '.' ? '_' : static_cast<char>(toupper(static_cast<unsigned char>(id[i])));
    HRSRC found = FindResourceW(module, wide(id).c_str(), MAKEINTRESOURCEW(10));     // 10: RT_RCDATA
    HGLOBAL held = found ? LoadResource(module, found) : 0;
    const char *bytes = held ? static_cast<const char *>(LockResource(held)) : 0;
    return bytes ? std::string(bytes, SizeofResource(module, found)) : std::string();
}

// made once and never destroyed: there is nothing to run when the DLL is unloaded
FileSystem &systemFileSystem() {
    static SystemFiles *files = new SystemFiles();
    return *files;
}

Environment &systemEnvironment() {
    static SystemEnvironment *environment = new SystemEnvironment();
    return *environment;
}

Paths defaultPaths(const std::string &programFolder, const std::string &outlook) {
    Paths p;
    p.programFolder = programFolder;
    if (p.programFolder.empty()) {
        wchar_t file[MAX_PATH * 4];
        DWORD n = GetModuleFileNameW(0, file, MAX_PATH * 4);
        p.programFolder = parent(narrow(std::wstring(file, n)));
    }
    p.programFolder = tidy(p.programFolder);
    p.outlook = outlook;
    p.shippedToolchain = combine(p.programFolder, "toolchain.json");
    std::string appData = systemEnvironment().variable("APPDATA");
    if (!appData.empty()) {
        p.userToolchain = combine(appData, "GRIDE\\toolchain.json");
        p.settings = combine(appData, "GRIDE\\settings.json");
    }
    return p;
}

}}
