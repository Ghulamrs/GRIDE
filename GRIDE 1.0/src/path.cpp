#include "path.h"

#include <cctype>
#include <climits>
#include <cstdio>
#include <cstdlib>
#include <cstring>

#ifdef _WIN32
#include <windows.h>
#include <direct.h>
#include <share.h>
#else
#include <dirent.h>
#include <sys/stat.h>
#include <unistd.h>
#endif

#ifdef __APPLE__
#include <mach-o/dyld.h>
#endif

namespace editor {
namespace path {

namespace {

#ifdef _WIN32
// UTF-8 to UTF-16; a name that is not UTF-8 is the ANSI code page's (path.h)
std::wstring wideOf(const std::string& text) {
    if (text.empty()) return std::wstring();
    const int size = static_cast<int>(text.size());
    UINT page = CP_UTF8;
    int n = MultiByteToWideChar(page, MB_ERR_INVALID_CHARS, text.data(), size, 0, 0);
    if (n <= 0) { page = CP_ACP; n = MultiByteToWideChar(page, 0, text.data(), size, 0, 0); }
    if (n <= 0) return std::wstring();
    std::wstring out(static_cast<size_t>(n), L'\0');
    MultiByteToWideChar(page, page == CP_UTF8 ? MB_ERR_INVALID_CHARS : 0, text.data(), size, &out[0], n);
    return out;
}

std::string utf8Of(const wchar_t* text, size_t length) {
    if (length == 0) return std::string();
    const int size = static_cast<int>(length);
    const int n = WideCharToMultiByte(CP_UTF8, 0, text, size, 0, 0, 0, 0);
    if (n <= 0) return std::string();
    std::string out(static_cast<size_t>(n), '\0');
    WideCharToMultiByte(CP_UTF8, 0, text, size, &out[0], n, 0, 0);
    return out;
}

// The name a W function is handed. Past 247 characters (CreateDirectoryW's limit, MAX_PATH less a file name of
// 8.3) an absolute name goes as \\?\C:\..., or \\?\UNC\server\share\..., where no MAX_PATH applies - that form takes
// no '/' and no "..", which absolute() has already taken out.
std::wstring nativeName(const std::string& path) {
    std::wstring wide = wideOf(path);
    if (wide.size() < 248) return wide;
    if (wide.compare(0, 4, L"\\\\?\\") == 0) return wide;
    std::wstring full = wideOf(absolute(path));
    for (size_t i = 0; i < full.size(); ++i) if (full[i] == L'/') full[i] = L'\\';
    if (full.size() > 2 && full[1] == L':') return L"\\\\?\\" + full;
    if (full.size() > 2 && full[0] == L'\\' && full[1] == L'\\') return L"\\\\?\\UNC\\" + full.substr(2);
    return wide;
}
#endif

struct Split {
    std::string root;
    std::vector<std::string> parts;
};

bool isLetter(char c) {
    return (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z');
}

std::string rootOf(const std::string& path) {
    if (path.size() >= 2 && path[0] == '/' && path[1] == '/') return "//";
    if (path.size() >= 2 && isLetter(path[0]) && path[1] == ':') return path.substr(0, 2) + "/";
    if (!path.empty() && path[0] == '/') return "/";
    return std::string();
}

Split split(const std::string& path) {
    Split out;
    out.root = rootOf(path);

    size_t at = out.root.size();
    if (out.root.size() == 3) at = 3;
    else if (out.root == "//") at = 2;
    else if (out.root == "/") at = 1;

    std::string name;
    for (; at <= path.size(); ++at) {
        char c = (at < path.size()) ? path[at] : '/';
        if (c != '/') { name += c; continue; }

        if (name.empty() || name == ".") { name.clear(); continue; }
        if (name == "..") {
            if (!out.parts.empty() && out.parts.back() != "..") out.parts.pop_back();
            else if (out.root.empty()) out.parts.push_back("..");
            name.clear();
            continue;
        }
        out.parts.push_back(name);
        name.clear();
    }
    return out;
}

std::string joined(const Split& s) {
    std::string out = s.root;
    for (size_t i = 0; i < s.parts.size(); ++i) {
        if (i) out += "/";
        out += s.parts[i];
    }

    if (!s.parts.empty() && !out.empty() && s.root.size() > 1 &&
        out.compare(0, s.root.size(), s.root) == 0) {
        return out;
    }
    return out.empty() ? std::string(".") : out;
}

std::string currentDirectory() {
#ifdef _WIN32
    std::vector<wchar_t> buffer(32768);
    DWORD got = GetCurrentDirectoryW(static_cast<DWORD>(buffer.size()), &buffer[0]);
    if (got == 0 || got >= buffer.size()) return std::string(".");
    std::string here = withSlashes(utf8Of(&buffer[0], got));
    if (here.compare(0, 4, "//?/") == 0) here.erase(0, 4);
    return here;
#else
    char buffer[4096];
    if (!getcwd(buffer, sizeof buffer)) return std::string(".");
    return withSlashes(buffer);
#endif
}

#ifndef _WIN32
bool statOf(const std::string& path, struct stat& out, bool followLinks) {
    return (followLinks ? ::stat(path.c_str(), &out) : ::lstat(path.c_str(), &out)) == 0;
}
#endif

bool makeOneDirectory(const std::string& path) {
#ifdef _WIN32
    return CreateDirectoryW(nativeName(path).c_str(), NULL) != 0 || isDirectory(path);
#else
    return ::mkdir(path.c_str(), 0777) == 0 || isDirectory(path);
#endif
}

bool removeOneDirectory(const std::string& path) {
#ifdef _WIN32
    return RemoveDirectoryW(nativeName(path).c_str()) != 0;
#else
    return ::rmdir(path.c_str()) == 0;
#endif
}

bool removeFile(const std::string& path) {
#ifdef _WIN32
    return DeleteFileW(nativeName(path).c_str()) != 0;
#else
    return std::remove(path.c_str()) == 0;
#endif
}

bool isLink(const std::string& path) {
#ifdef _WIN32
    DWORD attributes = GetFileAttributesW(nativeName(path).c_str());
    return attributes != INVALID_FILE_ATTRIBUTES &&
           (attributes & FILE_ATTRIBUTE_REPARSE_POINT) != 0;
#else
    struct stat info;
    return statOf(path, info, false) && S_ISLNK(info.st_mode);
#endif
}

}

std::FILE* open(const std::string& path, const char* mode) {
#ifdef _WIN32
    // shared as fopen shares a file (_wfopen_s would hold it for itself)
    const std::wstring how = wideOf(mode ? mode : "rb");
    return _wfsopen(nativeName(path).c_str(), how.c_str(), _SH_DENYNO);
#else
    return std::fopen(path.c_str(), mode);
#endif
}

std::string environment(const std::string& name) {
#ifdef _WIN32
    const std::wstring wanted = wideOf(name);
    const DWORD size = GetEnvironmentVariableW(wanted.c_str(), NULL, 0);
    if (size == 0) return std::string();
    std::vector<wchar_t> value(size);
    const DWORD got = GetEnvironmentVariableW(wanted.c_str(), &value[0], size);
    return got == 0 || got >= size ? std::string() : utf8Of(&value[0], got);
#else
    const char* value = std::getenv(name.c_str());
    return value ? std::string(value) : std::string();
#endif
}

void setEnvironment(const std::string& name, const std::string& value) {
#ifdef _WIN32
    // the C runtime's wide one: it sets the process's own environment, which a child inherits, and keeps its narrow
    // copy - std::getenv's - in step
    _wputenv_s(wideOf(name).c_str(), wideOf(value).c_str());
#else
    if (value.empty()) unsetenv(name.c_str());
    else setenv(name.c_str(), value.c_str(), 1);
#endif
}

#ifdef _WIN32
std::wstring wide(const std::string& text) { return wideOf(text); }
std::string utf8(const std::wstring& text) { return utf8Of(text.data(), text.size()); }
std::wstring native(const std::string& path) { return nativeName(path); }
#endif

std::string withSlashes(const std::string& path) {
    std::string out = path;
    for (size_t i = 0; i < out.size(); ++i)
        if (out[i] == '\\') out[i] = '/';
    return out;
}

std::string absolute(const std::string& path) {
    if (path.empty()) return currentDirectory();

    std::string here = withSlashes(path);
    if (rootOf(here).empty()) here = join(currentDirectory(), here);

    std::string out = joined(split(here));
    return out == "." ? withSlashes(path) : out;
}

namespace {

// A path with its links resolved, where it exists; as given otherwise. On a Mac /tmp is a link to
// /private/tmp and the window spells a file one way while the project was opened the other, so a
// project's own file read as outside it: a comparison that fails as written is tried again this way.
std::string resolvedPath(const std::string& path) {
#ifdef _WIN32
    return absolute(path);
#else
    char buffer[PATH_MAX];
    if (::realpath(absolute(path).c_str(), buffer) == 0) return absolute(path);
    return withSlashes(buffer);
#endif
}

std::string relativeAsWritten(const std::string& path, const std::string& base) {
    Split here = split(absolute(path));
    Split from = split(absolute(base));
    if (here.root != from.root) return std::string();

    size_t same = 0;
    while (same < here.parts.size() && same < from.parts.size() &&
           here.parts[same] == from.parts[same])
        ++same;

    std::string out;
    for (size_t i = same; i < from.parts.size(); ++i) out += out.empty() ? ".." : "/..";
    for (size_t i = same; i < here.parts.size(); ++i) {
        if (!out.empty()) out += "/";
        out += here.parts[i];
    }
    return out.empty() ? std::string(".") : out;
}

}

std::string relativeTo(const std::string& path, const std::string& base) {
    std::string out = relativeAsWritten(path, base);
    if (!out.empty() && out.compare(0, 2, "..") != 0) return out;
    std::string resolved = relativeAsWritten(resolvedPath(path), resolvedPath(base));
    return (!resolved.empty() && resolved.compare(0, 2, "..") != 0) ? resolved : out;
}

std::string oneName(const std::string& path) {
    std::string name = absolute(path);
#ifdef _WIN32
    for (size_t i = 0; i < name.size(); ++i)
        name[i] = static_cast<char>(::tolower(static_cast<unsigned char>(name[i])));
#endif
    return name;
}

bool same(const std::string& one, const std::string& other) {
    if (oneName(one) == oneName(other)) return true;
    return oneName(resolvedPath(one)) == oneName(resolvedPath(other));
}

std::string parent(const std::string& path) {
    std::string here = withSlashes(path);
    while (here.size() > 1 && here[here.size() - 1] == '/') here.resize(here.size() - 1);

    size_t slash = here.rfind('/');
    if (slash == std::string::npos) return std::string();
    if (slash == 0) return "/";
    return here.substr(0, slash);
}

std::string filename(const std::string& path) {
    std::string here = withSlashes(path);
    size_t slash = here.rfind('/');
    return (slash == std::string::npos) ? here : here.substr(slash + 1);
}

bool endsIn(const std::string& name, const char* ending) {
    const size_t n = std::string(ending).size();
    return name.size() >= n && lower(name.substr(name.size() - n)) == lower(ending);
}

std::string lower(const std::string& text) {
    std::string s = text;
    for (char& c : s) if (c >= 'A' && c <= 'Z') c = static_cast<char>(c - 'A' + 'a');
    return s;
}

std::string join(const std::string& directory, const std::string& leaf) {
    if (directory.empty()) return withSlashes(leaf);
    if (leaf.empty()) return withSlashes(directory);

    std::string out = withSlashes(directory);
    if (out[out.size() - 1] != '/') out += "/";
    return out + withSlashes(leaf);
}

bool exists(const std::string& path) {
#ifdef _WIN32
    return GetFileAttributesW(nativeName(path).c_str()) != INVALID_FILE_ATTRIBUTES;
#else
    struct stat info;
    return statOf(path, info, true);
#endif
}

bool isDirectory(const std::string& path) {
#ifdef _WIN32
    DWORD attributes = GetFileAttributesW(nativeName(path).c_str());
    return attributes != INVALID_FILE_ATTRIBUTES &&
           (attributes & FILE_ATTRIBUTE_DIRECTORY) != 0;
#else
    struct stat info;
    return statOf(path, info, true) && S_ISDIR(info.st_mode);
#endif
}

bool makeDirectories(const std::string& path) {
    if (path.empty()) return false;

    Split here = split(absolute(path));
    std::string so_far = here.root.empty() ? std::string() : here.root;
    for (size_t i = 0; i < here.parts.size(); ++i) {
        so_far = so_far.empty() ? here.parts[i] : join(so_far, here.parts[i]);
        if (!isDirectory(so_far) && !makeOneDirectory(so_far)) return false;
    }
    return isDirectory(absolute(path));
}

bool rename(const std::string& from, const std::string& to) {
#ifdef _WIN32
    // as std::rename does it on Windows: a file that is there already is not replaced
    return MoveFileExW(nativeName(from).c_str(), nativeName(to).c_str(), MOVEFILE_COPY_ALLOWED) != 0;
#else
    return std::rename(from.c_str(), to.c_str()) == 0;
#endif
}

bool remove(const std::string& path) {
    if (isDirectory(path)) return removeOneDirectory(path);
    return removeFile(path);
}

bool removeTree(const std::string& path) {
    if (path.empty()) return false;

    Split here = split(absolute(path));
    if (here.parts.empty()) return false;

    if (!exists(path)) return true;

    if (isDirectory(path) && !isLink(path)) {
        bool ok = true;
        std::vector<Entry> inside = entries(path);
        for (size_t i = 0; i < inside.size(); ++i)
            if (!removeTree(join(path, inside[i].name))) ok = false;
        return removeOneDirectory(path) && ok;
    }
    return removeFile(path);
}

std::string tempDir() {
#ifdef _WIN32
    std::string out = environment("TEMP");
    if (out.empty()) out = environment("TMP");
    if (out.empty()) out = ".";
#else
    const char* named = std::getenv("TMPDIR");
    std::string out = named ? named : "/tmp";
#endif
    out = withSlashes(out);
    while (out.size() > 1 && out[out.size() - 1] == '/') out.resize(out.size() - 1);
    return out;
}

std::string homeDir() {
#ifdef _WIN32
    std::string named = environment("USERPROFILE");
    if (named.empty()) named = environment("HOMEPATH");
#else
    std::string named = environment("HOME");
#endif
    if (named.empty()) return std::string();

    std::string out = withSlashes(named);
    while (out.size() > 1 && out[out.size() - 1] == '/') out.resize(out.size() - 1);
    return out;
}

std::string programFile() {
#ifdef _WIN32
    // a long name too: MAX_PATH cut an installation's deep folder off; and wide, so GRIDE installed under a folder
    // named in Urdu finds its tools, its compile.dll and its settings.json beside it (1.10.48)
    std::vector<wchar_t> buffer(32768);
    DWORD wrote = GetModuleFileNameW(NULL, &buffer[0], static_cast<DWORD>(buffer.size()));
    if (wrote == 0 || wrote >= buffer.size()) return std::string();
    std::string here = withSlashes(utf8Of(&buffer[0], wrote));
    if (here.compare(0, 4, "//?/") == 0) here.erase(0, 4);
    return here;
#elif defined(__APPLE__)
    char buffer[4096];
    uint32_t room = sizeof buffer;
    if (_NSGetExecutablePath(buffer, &room) != 0) return std::string();
    return absolute(withSlashes(std::string(buffer)));
#else
    char buffer[4096];
    ssize_t wrote = readlink("/proc/self/exe", buffer, sizeof buffer - 1);
    if (wrote <= 0) return std::string();
    buffer[wrote] = 0;
    return withSlashes(std::string(buffer));
#endif
}

std::string programDirectory() {
#ifdef _WIN32
    const std::string file = programFile();
    return file.empty() ? std::string() : parent(file);
#elif defined(__APPLE__)
    char buffer[4096];
    uint32_t room = sizeof buffer;
    if (_NSGetExecutablePath(buffer, &room) != 0) return std::string();

    return parent(absolute(withSlashes(std::string(buffer))));
#else
    char buffer[4096];
    ssize_t wrote = readlink("/proc/self/exe", buffer, sizeof buffer - 1);
    if (wrote <= 0) return std::string();
    buffer[wrote] = 0;
    return parent(withSlashes(std::string(buffer)));
#endif
}

std::string besideProgram(const std::string& name) {
    if (name.empty()) return std::string();

    std::string where = programDirectory();
    if (where.empty()) return std::string();

    // **The name as asked for first, and only then with `.exe`.** The programs are cc1.exe and so
    // on everywhere now, so appending on Windows turned "cc1.exe" into a search for cc1.exe.exe;
    // About reported all three compilers absent while standing beside them. The fallback stays for a bare name, which a caller that never thought about Windows writes.
    std::string full = join(where, name);
    if (exists(full) && !isDirectory(full)) return full;

#ifdef _WIN32
    full = join(where, name + ".exe");
    if (exists(full) && !isDirectory(full)) return full;
#endif

    return std::string();
}

std::string onPath(const std::string& name) {
    if (name.empty() || name.find_first_of("/\\") != std::string::npos) return std::string();
    const std::string list = environment("PATH");
    if (list.empty()) return std::string();
#ifdef _WIN32
    const char split = ';';
#else
    const char split = ':';
#endif
    size_t at = 0;
    while (at <= list.size()) {
        size_t cut = list.find(split, at);
        if (cut == std::string::npos) cut = list.size();
        std::string dir = list.substr(at, cut - at);
        at = cut + 1;
        // An empty entry, or ".", is the current directory: a tool is never found there.
        if (dir.empty() || dir == ".") continue;
        std::string full = join(dir, name);
        if (exists(full) && !isDirectory(full)) return full;
#ifdef _WIN32
        full = join(dir, name + ".exe");
        if (exists(full) && !isDirectory(full)) return full;
#endif
    }
    return std::string();
}

std::vector<Entry> entries(const std::string& directory, bool* ok) {
    std::vector<Entry> found;
    if (ok) *ok = false;

#ifdef _WIN32
    WIN32_FIND_DATAW data;
    HANDLE search = FindFirstFileW(nativeName(join(directory, "*")).c_str(), &data);
    if (search == INVALID_HANDLE_VALUE) return found;
    if (ok) *ok = true;

    do {
        Entry entry;
        entry.name = utf8Of(data.cFileName, wcslen(data.cFileName));
        if (entry.name == "." || entry.name == ".." || entry.name.empty()) continue;
        entry.directory = (data.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) != 0;
        // dwReserved0 is the reparse tag where the attribute is set
        entry.link = (data.dwFileAttributes & FILE_ATTRIBUTE_REPARSE_POINT) != 0 &&
                     (data.dwReserved0 == IO_REPARSE_TAG_MOUNT_POINT || data.dwReserved0 == IO_REPARSE_TAG_SYMLINK);
        found.push_back(entry);
    } while (FindNextFileW(search, &data));
    FindClose(search);
#else
    DIR* open = opendir(directory.c_str());
    if (!open) return found;
    if (ok) *ok = true;

    while (struct dirent* it = readdir(open)) {
        Entry entry;
        entry.name = it->d_name;
        if (entry.name == "." || entry.name == "..") continue;
        entry.directory = isDirectory(join(directory, entry.name));
        entry.link = isLink(join(directory, entry.name));
        found.push_back(entry);
    }
    closedir(open);
#endif
    return found;
}


// ---- the names (path.h) -----------------------------------------------------------------------

namespace {

bool sameName(const std::string& a, const std::string& b) {
    if (a.size() != b.size()) return false;
    for (size_t i = 0; i < a.size(); ++i)
        if (std::tolower(static_cast<unsigned char>(a[i])) != std::tolower(static_cast<unsigned char>(b[i]))) return false;
    return true;
}

// %VAR% as the environment has it; a % that opens no variable set is the text's own.
std::string environmentFilled(const std::string& text) {
    std::string out;
    size_t from = 0;
    for (size_t at = text.find('%'); at != std::string::npos; at = text.find('%', from)) {
        const size_t end = text.find('%', at + 1);
        if (end == std::string::npos) break;
        const std::string value = environment(text.substr(at + 1, end - at - 1));
        out.append(text, from, at - from);
        if (!value.empty()) { out += value; from = end + 1; }
        else { out += '%'; from = at + 1; }
    }
    return out.append(text, from, std::string::npos);
}

}

void Names::add(const std::string& name, const std::string& value) {
    if (!name.empty() && !find(name)) table_.push_back(std::make_pair(name, value));
}

void Names::addFolder(const std::string& name, const std::string& dir) {
    if (dir.empty()) return;
    const char last = dir[dir.size() - 1];
#ifdef _WIN32
    add(name, last == '\\' || last == '/' ? dir : dir + '\\');
#else
    add(name, last == '/' ? dir : dir + '/');
#endif
}

const std::string* Names::find(const std::string& name) const {
    for (size_t i = 0; i < table_.size(); ++i)
        if (sameName(table_[i].first, name)) return &table_[i].second;
    return 0;
}

// Deeper than 8 a value naming a name names itself.
std::string Names::fill(const std::string& text, const std::string& entry, int depth) const {
    std::string out;
    size_t from = 0;
    for (size_t at = text.find("$("); at != std::string::npos; at = text.find("$(", from)) {
        const size_t end = text.find(')', at + 2);
        if (end == std::string::npos) break;
        const std::string name = text.substr(at + 2, end - at - 2);
        const std::string* value = depth < 8 ? find(name) : 0;
        out.append(text, from, at - from);
        if (value) out += fill(*value, entry, depth + 1);
        else {
            if (unknown_.empty()) { unknown_ = name; unknownIn_ = entry; }
            out.append(text, at, end + 1 - at);
        }
        from = end + 1;
    }
    return out.append(text, from, std::string::npos);
}

std::string Names::expand(const std::string& text) const { return environmentFilled(fill(text, text, 0)); }

std::vector<std::string> Names::expandAll(const std::vector<std::string>& list) const {
    std::vector<std::string> out;
    for (size_t i = 0; i < list.size(); ++i) out.push_back(expand(list[i]));
    return out;
}

}
}
