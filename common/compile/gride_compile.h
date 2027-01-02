// gride_compile.h - the block: one piece of code that turns a project, its settings and toolchain.json into the
// commands of a build, for GRIDE's three outlooks. It plans and never runs a build: it opens no
// window and keeps no state between calls. Design: common\Common_Compilation_Design.md.
//
// The DLL is compile.dll; this header is not compile.h because White's own runner is src\compile.h.
// The DLL and its callers are built together (same compiler, /MD) and never mixed from two releases: a caller
// compares version() with GRIDE_COMPILE_VERSION when it loads the DLL and refuses another number.
#ifndef GRIDE_COMPILE_H
#define GRIDE_COMPILE_H

#ifndef RC_INVOKED
#include <string>
#include <map>
#include <utility>
#include <vector>
#endif

#if defined(GRIDE_COMPILE_STATIC)      // the block's own tests take its sources in, with no DLL between
#define GRIDE_COMPILE_API
#elif defined(GRIDE_COMPILE_EXPORTS)
#define GRIDE_COMPILE_API __declspec(dllexport)
#else
#define GRIDE_COMPILE_API __declspec(dllimport)
#endif

#define GRIDE_COMPILE_MAJOR 1
// 1.2 (2026-11-25): what the user trial of Setup 1.10.5 found of the build - a step that failed without saying
// "error" is one (G2) and a crash is named; a .pro's key nothing reads and a settings file's compiler options are
// said in the log (G1, G3); a library target is refused by name (G3).
// 1.3 (2026-12-02): "Treat .c as .cpp" (the user's option) - where the settings say so, a C++ project's .c file is a
// C++ source: a pattern of a C++ extension takes it, the C++ compiler compiles it, and the compiler is told so where
// it goes by the name (a tool's asLanguageFlags in toolchain.json: cpp11's -xc++).
// 1.4 (2026-12-02): what the review of the same day found of "Treat .c as .cpp" - a file whose group, project or
// settings name a compiler of C alone stays C (the build was refused); a C++ pattern leaves the .c files a "*.c"
// pattern of the project asks for; names are not rewritten as a pattern that would bring an unnamed .c file in; and
// the option is read from the asking outlook's own key, so that an outlook's box says what its builds do.
// 1.5 (2026-12-03): the review's open findings - a linker command file among a C6747 project's own files is the one
// linked where the configuration names none (Grey adds it as a file); a second is said.
// 1.6 and 1.7 (2026-12-04): the C6747's interrupt projects and the .asm and .s inputs - their entries are in
// common\Common_Compilation_Design.md, section 10.
//
// 1.8 (2026-12-07): the folders of the sources a build compiles and of every header the project lists are include
// folders of its compiles, last, where the files are in more than one folder; a folder holding a header named as a
// compiler's own (string.h, windows.h) is left out and said; two listed headers of one name in two folders are said.
// 1.9 (2026-12-09): a Code Composer Studio 3.x project (.pjt) is read as the .pro it means - its Source lines, its
// compiler's -i folders and -d defines and its linker's -l, -i, -heap, -stack, -c and -e for Debug and Release, a
// library project's objects kept - and what GRIDE does not honour of it is said; a .pjt is never written.
// 1.10 (2026-12-09): a library project for a target whose toolchain names an archiver (the C6747's ar6x) packs its
// objects into a library - where its "target" or its configuration's outputName says when that ends in .lib or .a
// (a .pjt's Archiver -o), else <name>.lib among the outputs; other targets keep their objects, as before.
// 1.11 (2026-12-09): a folder the settings name relative to the installation ("lib": "lib") names nothing where no
// installation is found, as one not named does; it was looked up against the current folder, so White, which stays
// in its own, gave c90 "-Ilib" and Black and Grey, in the project's, did not (the census of the three, 2026-12-09).
// 1.12 (2026-12-10): one compiler to a project (the user's "If all files in the project without any exception are
// .c/.C only then it may consider it c90 project otherwise it would be C++ and cpp11 would be using instead"). A
// project whose sources and headers hold one C++ file - .cpp .cc .cxx .c++, or a .hpp .hh .hxx header - is a C++
// project, and its .c files go to the C++ compiler as C++ (cpp11 -xc++), where c90 compiled them beside cpp11's
// objects; a project of .c files, with .h headers and assembly, stays c90's. A compiler named for a group or the
// project keeps its files (c90 named compiles C; since 1.24 a group's word for C or C++ gives way to the project's), and a target whose C++ compiler cannot be told a file is C++ (cl,
// clang, cl6x) is as before. The compile line says which file made the project C++.
//
// 1.13 (2026-12-14): Workspace::userNames(), the names of settings.json's "paths" with their $(NAME)s and %NAME%s
// filled in - for the outlooks' CCS import, which looks a ${NAME} up there before it gives an include folder up (the
// user's "which standard path definition be ported to the new GRIDE environment from CCS74 be taken care of").
//
// 1.14 (2026-12-14, Fable 5.2's review of everything since Setup 1.10.23): "one compiler to a project" was four rules -
// the block's and the three outlooks' own planners each had its own list of C++ files. Now one: Definitions::makesCpp,
// asked by the plan and given to the outlooks as Workspace::cppFileOf. A CCS 3.x project (.pjt) is compiled as CCS
// compiled it, each file by its name, as the outlooks' CCS 7.4 imports follow the project's --cpp_default.
//
// 1.15 (2026-12-16, the audit of the same day, I1-I4): a configuration stored in both forms - Grey's "buildConfigurations"
// entry and Black's "configurations" entry - is the two merged field by field, Black's over Grey's where it says
// something, and the log says which fields came from which; an entry of Black's holding only what its Properties
// dialog wrote unasked is not read. Grey's default output folder is the rule's. A configuration's asmFlags reach the
// assembler as $(AsmFlags); an "optimise" still in a .pro is said, as not read.
// Corrected the same day by the approval review of the work package: "c6747.cmd", which Black gave every C6747
// configuration, is unasked only where the project's folder has no such file - with one it is the project's, and is
// linked as 1.14 linked it; $(Optimise) stays a placeholder, filled with nothing as it always was and said where a
// template names it - taken away, it stopped every build of a machine whose toolchain.json names it; a folder with a
// slash at its end is the same folder, and a list of blank entries says nothing.
//
// 1.16 (2026-12-16, the audit's I5, I6 and I17): the settings file the build reads is the one the outlook loaded -
// Paths::settings, which Black and Grey now fill (Block::SettingsFile) as White did: in a portable copy the
// settings.json beside GRIDE.exe, not %APPDATA%'s. A .pro's "activeConfiguration", "indent" and "tabs", which the
// outlooks write, are known keys. The note that the settings hold "compilerOptions", printed on every build, is gone.
// gride-plan says when the file its -settings names is not there.
//
// 1.17 (2026-12-17, the user's "on opening an imported ccs project, it leave it read-only, which hinders in compilation
// process" and "Keep changes in workspace"): a CCS project stays CCS's and its files are never written, but GRIDE's own
// changes to it - per configuration its include folders, its defines, its Compiler Options and which files it builds,
// and the files it holds - are kept in a file beside the project, .gride\edits.json (the user's "file beside the
// project", 2026-12-18: ccsEditsFile), and laid over what the CCS files say (Request::edits,
// projectAsPro's `edits`; and the libraries a configuration links, the user's "add the Libraries field"). A value the user has not changed still follows the CCS files. The block plans a CCS 3.x
// project (.pjt) with them; the outlooks read a CCS 7.4 / 5.5 project themselves and lay the same changes over it. A
// configuration of a .pro may now say its own "excludeFromBuild", beside the project's.
//
// 1.18 (2026-12-21, the mending plan's WP6.1, the plug-in study's S1): a tool of toolchain.json says its contract - what
// its compile "writes" (assembly or an object; it was guessed from $(ObjFile) alone, so a compiler that names its own
// object was given to the assembler), the "contract" its command line keeps, and the versions of it this GRIDE takes
// ("version"."min") and was tested with ("tested"). A build says a tool whose version is outside them. The version is
// asked through Environment::versionLine - a tool that names none of the two is never asked. And the Compiler Options
// go by neutral names (S3): "c.opt" and "cxx.opt" where they were "c90.opt" and "cpp11.opt", so that the name does not say
// which compiler reads it; "asm.compress" is the assembler's, which toolchain.json now says. A project, settings file or
// toolchain.json of the user's with the former names is read as before (compilerOptions.aliases).
//
// 1.19 (2026-12-22; the user: "module compatibility management through version numbering"): the parts of the toolchain
// are held to each other by their versions. toolchain.json's "interfaces" names what passes between two parts - the
// assembly a compiler writes and the assembler reads, the image the linker writes and the simulator loads, what a
// program asks of its runtime library - and the levels each has had; every tool and library says, by its own version,
// the level it needs and the level it has. Two parts go together when the one that has an interface has at least the
// level the other needs. A build says a pair that does not (it goes on, as with a tool outside its tested version);
// Workspace::toolVersion says it of a tool, for Black's Toolchain Check; Workspace::compatibility gives the whole
// installation's findings and table, which gride-plan -compat prints, and the Setup build refuses a set that fails it.
//
// 1.20 (2026-12-23; the user: "Such a huge file - any few character changed, whole file got scratched!!!"): a
// toolchain.json that is not there or does not read no longer stops every build. The block carries the file as it was
// when it was built, in compile.dll itself (compile.rc names common\toolchain.json, so it is that build's file and no
// copy kept by hand); it stands for the file beside the program, and every build says so in a warning that names the
// file, what is wrong and its line and column - the JSON reader says a line and a column where it said a count of
// characters. The compatibility rules of 1.19 are a file of their own, common\compatibility.json, beside
// toolchain.json: the "interfaces" table and what each tool and library needs and has, a page to read in place of
// lines among 1,300; it is laid over toolchain.json, the block carries it in the same way, and nothing wrong with it
// stops a build. And gride-plan -compat fails where it could not check: a file of the two that was not read (the
// built-in copy is what the parts were then held to) and a folder with no tool whose version can be told are each a
// NOT CHECKED: line and exit code 1 - a missing comma had it say "compatible".
//
// 1.21 (2026-12-23; the user: "When I selected cpp11 as compiler ... IT fails to run cpp11, instead telling me the first
// file I encountering is .c and c90 would be required to compile it"): the compiler the user selects wins. cpp11 named
// by a group, the project or the settings compiles every .c given to it as C++ (-xc++), in a project of .c files alone
// too, where it was refused ("cpp11 does not compile C: a.c"). One C++ file binds the whole project to cpp11 whatever
// is selected ("if only one .cpp file exist in a project, you find yourself bound to use cpp11"): c90 named in such a
// project is said in a note, and every file goes to cpp11, its .c files as C++ - it kept the .c files C and refused
// the C++ ones. Automatic is the rule of 1.12; Shalimar and cl are as they were; a CCS 3.x project is compiled as CCS
// compiled it. And a file a pattern gave that is renamed out of the pattern's reach (b.c to b.cpp under *.c) stays in
// its group, written as Add to Project writes it: the project lost it without a word, and with it its one C++ file.
// Also in 1.21 (the user: ".cmd and .asm inside a .c project or .cpp project, would be acceptable to all of the options
// other than shalimar", "along with a .lib file going directly to linker"): a .lib among the project's files - and a
// .a where the target is not Windows - is linked, after the project's "libraries", whatever compiler is selected; a
// group could hold one and the link never took it. Assembly (.s, .asm) and a linker command file were already the
// target's assembler's and linker's under every choice, and are checked so now; a Shalimar build is as it was. And a C,
// C++ or assembly source - on the emulated target a .cmd of MEMORY or SECTIONS - lying in a folder the project's own
// entries reach, that no group takes and nothing excludes, is said once as a warning ("b.cpp is in the project's
// folder and no group takes it, so it is not built - add it to a group (Add to Project)"): b.c renamed b.cpp outside
// GRIDE under "*.c" was left out without a word, and the link missed its functions.
// And (the user: "In 1.10.45, I'd to give the project the complete/absolute library path of GRIDE/lib"): a library the
// project's "libraries" names by its file name alone (printf6x.lib) and that is not in the project's folder is taken by
// its full path from GRIDE's own library folders of the target (on Windows those of the C runtime in force) - it was
// joined to the project's folder and the link failed; found nowhere, it is as before with where it was looked for said.
//
// 1.22 (2026-12-23; Setup 1.10.47's workspace design, the user's shape: a program that uses libraries, which use
// libraries, with prebuilt libraries beside them): projects reference each other in their .pro. A .pro says its "kind"
// (program or library; else its template, as before), its "references" (other .pro files, by path; "link": false for
// build order alone), its "exports" (the include folders it gives its users) and its "prebuilt" libraries (header
// folders, and files by target and configuration); $(TargetFolder) is the target's folder name. A library project is
// written on Windows too, by link /LIB (toolchain.json's "archiver" role and "archive" operation), a long line through
// a response file. Workspace::graph reads a project and all it reaches - or a workspace's list - in build order, with
// levels, and says a ring, a reference not there, two projects of one name and a linked library not built for the
// target. A plan takes what its references give: the exports and prebuilt header folders to the compiles, and for a
// program the libraries of every library it reaches, users first, their prebuilt files and "libraries" after, its own
// prebuilt files last - each an input of the link, so a child rebuilt relinks the parent and recompiles nothing. A
// library a reference makes that is not built is an error unless the caller builds the graph (withReferences); a
// prebuilt file not there is an error, a prebuilt library of the other target's kind a warning, and so is a file the
// old "libraries" key names that is not there - it was given to the linker in silence. gride-plan plans and builds a
// .grws, or a .pro with -references, project after project (-order prints the order; a project that failed skips those
// that reach it); workspaceProjects reads a .grws's list; the CLR bridge gives Block::Graph. Also (2026-12-24, the
// user: "make it one/two liner ... thread ... index 1, 2, 3, 4 ... like, 1>"): the log hands the screen one line for a
// compile that ended well - "1> [3/14] compile   main.c       c90 - 0 errors", the compiler's own summary at its end -
// and one for the assembles of a build that all ended well; the kept log holds every line as before. finished() takes
// the worker that ran the step (1, 2 ...), whose number begins the step's lines; Black, Grey and White number their
// workers, gride-plan runs one at a time as worker 1.
// 1.23 (2026-12-28, Setup 1.10.49; GRIDE1's work for Shalimar 2.0, which left the number at 1.22): a Shalimar program's
// calls to C and C++ go through bridges. The planner asks the compiler which there are (toolchain.json's "listBridges",
// shalimar --bridge; Host::output runs it and reads what it prints), gives the compile step the <name>.bridge<N> files
// written beside the program's assembly, assembles each and links them with the program and the project's libraries;
// each function is checked against the header beside the file that declares it. A Shalimar program's C stays C beside
// its C++, and one that calls neither links as before.
// 1.24 (2026-12-29, Setup 1.10.50; the user's decision: "the project's pick win, logs overrides"): one compiler to a
// project. A group that names a compiler of C or C++ (c90, cpp11, cl) gives way to the project's choice - the
// project's word, else the settings', else Automatic - and the build says so once a group, in a note, where its files
// then go to another compiler. A group naming the Shalimar compiler keeps its files, and a CCS 3.x project is compiled
// as CCS compiled it. Also (the user, 2026-12-29) the build log is one line a file: a compile and the assemble of what
// it wrote are one item, "1> account.c    c90 \u2192 masm - 0 errors" (the arrow U+2192 in UTF-8), a link or an archive
// one by the file it writes, "1> c-bank.exe   link - 0 errors"; under it each error and warning its tools wrote, one
// line each after the same worker, and where a tool that failed wrote none, what it said. No [n/m] counter, on the
// screen or in the kept log, which has the same lines with every reason, command and all the tools wrote under them.
// A build ends "Success!" or "Failed!". Command lines are off the screen unless asked for (showCommands; gride-plan
// -commands), and gride-plan writes a console in UTF-16 so that the arrow shows whatever its code page.
// 1.25 (2026-12-30, Asghar's copy, for the macOS outlook GRIDEm): a library named by its path goes to the link as it is
// where the linker's library flag is joined to a name to look up (cc's -l), a Linux or macOS host link; Windows' flag
// is empty, so its links are 1.24's. A preprocessor's message on the screen is one line, file:line:col: error: (log.cpp).
// 1.26 (2026-12-30): a header a referenced library lists is an input of each compile step that #includes it, directly
// or through other headers, in the projects that reach the library by linked references: a Build after it changes
// compiles those files again, and no others (an #include by a macro takes every header of the libraries).
// 1.27 (2026-12-30; the user's choice for the evaluation's F2, "Clean own files"): a project whose output or object
// folder is another project's too - two .pro files in one folder - has Clean and Rebuild delete its own files there
// (Plan::cleanFiles) and empty no shared folder; a workspace's graph notes the projects that share a folder.
// 1.28 (2026-12-30; the user: "Yes, add it", and "struct alignment's default value would be 8"): Struct Member Alignment,
// Visual Studio's /Zp, a setting of a GRIDE project. A .pro's "structAlignment" is 1, 2, 4, 8 or 16 - none, or
// "default", is 8 - and a configuration's entry may say its own. c90 and cpp11 are given -Zp<n> (toolchain.json's
// structAlignmentFlag) for a value other than 8, in $(ConfigFlags): the dry run, the kept log and the steps' stamps have
// it, so a change compiles every file again; shalimar, the assemblers and the linker are not told, and a compiler of C
// or C++ with no such flag (cl, selected) is not told and said so in a note. Another value is an
// error naming it; on the C6747 (its target's "structAlignment"."least": 8) 1, 2 or 4 is one error, "structAlignment 1 is
// not supported for the C6747: its loads are aligned only". A compiler older than the first to take -Zp - c90 1.40,
// cpp11 2.18, compatibility.json's "compile-switches" - is said once. gride-plan -patterns writes no "structAlignment" of
// 8. toolchain.json's cl "projectSettings" maps a Visual Studio project's StructMemberAlignment to /Zp<n>.
// 1.29 (2027-01-02): sx, the Shalimar compiler with the matrix types, beside shalimar. A project or a group that names
// "sx" is compiled by it; shalimar stays the compiler of every other. Both link the one runtime, shmrt, whose version is
// read from its library now and held to what the two ask of it (compatibility.json's "shalimar-runtime").
#define GRIDE_COMPILE_MINOR 29
#define GRIDE_COMPILE_NUMBER "1.29"
#define GRIDE_COMPILE_VERSION "compile " GRIDE_COMPILE_NUMBER " - plans GRIDE's build commands"

// the resource compiler reads the numbers above for the files' version resources (compile.rc, gride-plan.rc), and
// nothing below
#ifndef RC_INVOKED

namespace gride { namespace compile {

// ---- what the block asks of its caller -------------------------------------------------------------------
// The planner makes no operating-system call. Files and the environment reach it through these two, so a
// test can give it a machine that is not there. systemFileSystem() and systemEnvironment() are this machine's.
// Every path is UTF-8.

struct FileSystem {
    virtual ~FileSystem() {}
    virtual bool isFile(const std::string &path) = 0;
    virtual bool isDirectory(const std::string &path) = 0;
    virtual bool read(const std::string &path, std::string &bytes) = 0;
    virtual bool write(const std::string &path, const std::string &bytes) = 0;     // makes the folders above it
    virtual long long modified(const std::string &path) = 0;                       // 0 when it is not there
    virtual std::vector<std::string> list(const std::string &folder) = 0;          // names; a folder's ends in '\'
    // 1.17: a file taken away, or given another name (one already there replaced); false where it cannot be
    virtual bool remove(const std::string &) { return false; }
    virtual bool move(const std::string &, const std::string &) { return false; }
};

struct Environment {
    virtual ~Environment() {}
    virtual std::string variable(const std::string &name) = 0;                     // "" when not set
    virtual std::string registry(const std::string &key, const std::string &value) = 0;   // HKLM; "" when absent
    // 1.18: the first line `program` prints for `arguments` ("--version"); "" where it cannot be asked. This machine's
    // starts the tool, waits three seconds at most, and remembers the answer while the file stays as it is.
    virtual std::string versionLine(const std::string &, const std::string &) { return std::string(); }
    // what `program` prints on its standard output for `arguments`, run in `folder`; false where it could not be
    // started, failed, or took more than ten seconds. The Shalimar compiler is asked for a program's bridges so.
    virtual bool output(const std::string &, const std::vector<std::string> &, const std::string &, std::string &) { return false; }
};

GRIDE_COMPILE_API FileSystem &systemFileSystem();
GRIDE_COMPILE_API Environment &systemEnvironment();

// The files a workspace is read from, and where GRIDE.exe is. defaultPaths() gives the installed layout:
// toolchain.json beside the program, the user's toolchain.json and settings.json in %APPDATA%\GRIDE.
struct Paths {
    std::string shippedToolchain;     // <program folder>\toolchain.json; compatibility.json is read from beside it (1.20)
    std::string userToolchain;        // %APPDATA%\GRIDE\toolchain.json - may be absent
    std::string settings;             // the settings file the outlook loaded (portable: beside GRIDE.exe); defaultPaths()
                                      // gives %APPDATA%\GRIDE\settings.json - may be absent
    std::string programFolder;        // where GRIDE.exe and the tools are
    std::string outlook;              // "Black", "Grey", "White", or "" - whose old settings keys are read first
};

GRIDE_COMPILE_API Paths defaultPaths(const std::string &programFolder, const std::string &outlook);

// ---- a request and its plan ------------------------------------------------------------------------------

enum Action { Build, Rebuild, Clean, CompileFile, Run, Emulate, Simulate, Verify, Debug, Convert };

struct Request {
    std::string project;              // the .pro, full path
    std::string configuration;        // "Debug" or "Release"
    std::string target;               // toolchain.json's arch (x86_64-windows, tms6747 ...) or its ideTarget
    Action action;
    std::string file;                 // CompileFile: the source
    std::vector<std::string> arguments;
    bool native;                      // the user's yes to the native-tools question (Plan::asksNative)
    std::string workspaceFolder;      // Black's workspace folder, for $(WorkspaceDir); "" is the project's
    // GRIDE's own changes to a CCS 3.x project (.pjt): the JSON of its "edits" (1.17, projectAsPro below), as the outlook
    // holds them now - "{}" for none. "": the block reads them from the project's own folder (ccsEditsFile below), as
    // gride-plan does; a .pro is GRIDE's own and takes none.
    std::string edits;
    // 1.22: the projects this one references are built in this same run, before it (a caller that builds the graph, a
    // dry run, the planned log): a library of theirs that is not there yet is no error
    bool withReferences;
    Request() : action(Build), native(false), withReferences(false) {}
};

struct Problem {
    std::string severity;             // "error" | "warning" | "note"
    std::string file;                 // the file it is about, or ""
    std::string text;
};

struct Step {
    std::string kind;                 // compile | assemble | link
    std::string tool;                 // toolchain.json's id (c90, masm, link ...)
    std::string program;              // the path found; the tool's file name when it was not found
    std::vector<std::string> argv;    // one element per argument, unquoted; argv is the plan
    std::string directory;            // where it runs
    std::vector<std::pair<std::string, std::string> > environment;   // this step's own additions, nothing else
    std::vector<std::string> inputs, outputs;
    std::string stamp;                // program, argv and environment, hashed: a changed stamp means run again
    std::string encoding;             // what the tool writes: "utf-8" | "oem"
    std::string diagnostics;          // the dialect of its messages (toolchain.json's diagnostics)
    std::string shown;                // what the step is about, for the log: "main.c", "main.s, account.s"
    std::string why;                  // which rule of the design's section 4 chose this tool, in words
    int wave;                         // steps of one wave may run together; waves run in order
    Step() : wave(0) {}
};

// what one entry of a group gave (the design's 3.4), for the log's "files" line and the explorers
struct Listed {
    std::string group, entry;         // "Sources", "*.cpp"
    bool pattern;                     // the entry has a * or a ?
    std::vector<std::string> files;   // relative to the project, '/' between folders, in build order
    Listed() : pattern(false) {}
};

struct Plan {
    std::vector<Step> steps;
    std::vector<std::pair<std::string, std::string> > files;   // files to write before the first step: path, text
    std::vector<Problem> problems;    // an "error" among them: the plan is not to be run
    bool asksNative;                  // the native-tools question applies to this build
    std::string program;              // what the link writes
    std::string outputFolder, objectFolder;
    std::vector<std::string> cleans;  // Clean and Rebuild: the folders to empty first
    std::vector<std::string> cleanFiles;   // 1.27: and the files to delete first - the project's own, in a folder another
                                      // project shares, which is not emptied
    std::vector<Listed> listed;       // the build's groups, entry by entry
    std::vector<std::string> notes;   // what the block decided and an outlook may show ("Microsoft's runtime is linked ...")
    Plan() : asksNative(false) {}
    bool runnable() const {
        for (size_t i = 0; i < problems.size(); ++i) if (problems[i].severity == "error") return false;
        return true;
    }
};

// ---- the graph of references (1.22, the workspace design of Setup 1.10.47) -----------------------------------
// What the .pro files say of each other: a project's "references" name the projects it uses, by their .pro. The graph
// is the projects one or several roots reach, dependencies first. It is read from the files and runs nothing; the
// outlook builds its projects one after another, each planned by plan() as when it is built alone.

struct Reference {                    // one entry of a .pro's "references"
    std::string project;              // the .pro it names, full path
    bool link;                        // false: build order only
    Reference() : link(true) {}
};

struct GraphProject {
    std::string project, name;        // the .pro, full path; its name
    std::string kind;                 // "program" | "library"
    std::string output;               // what its build writes for the configuration and target asked, "" for none
    bool builds;                      // false: it does not build for this target (its "targets", its "arch")
    std::vector<Reference> references;    // its own, as written - those that are not there too
    int level;                        // 0: uses nothing; else one more than the highest level it uses
    GraphProject() : builds(true), level(0) {}
};

struct Graph {
    std::vector<GraphProject> order;  // dependencies first; the roots last
    std::vector<Problem> problems;    // an "error" among them: nothing of it is to be built
    bool usable() const {
        for (size_t i = 0; i < problems.size(); ++i) if (problems[i].severity == "error") return false;
        return true;
    }
};

// ---- a project's files as an outlook holds them (the design's 3.4) ---------------------------------------
// The groups of a project in order, each with its entries as written - names and patterns - and the project's
// "exclude". An outlook gives them from its own model, which may be ahead of the .pro on disk, asks the block
// what they give and what a change makes of them, and keeps the answer; it expands no pattern itself.
struct FileGroup {
    std::string name;
    std::vector<std::string> entries;
};

struct ProjectEntries {
    std::vector<FileGroup> groups;
    std::vector<std::string> exclude;
};

struct EntriesChange {
    ProjectEntries entries;           // as they are to be written
    bool changed;                     // false: they already say it, and `entries` is what was given
    std::string note;                 // one line for the outlook's Output, or ""
    EntriesChange() : changed(false) {}
};
// one row of toolchain.json's Compiler Options, as a dialog shows it (1.18: White's table, which had its own copy)
struct CompilerOption {
    std::string id, tab, label, hint, control;        // control: "check" | "choice" | "text"
    std::vector<std::string> choices;
    std::string debugDefault, releaseDefault;
};

// ---- the workspace ---------------------------------------------------------------------------------------
// toolchain.json (shipped, with the user's changes merged in) and the build settings, read once by load().
// A project is read afresh by every plan(). Only this class and the functions below are exported; the records
// above are plain structures.

struct WorkspaceData;      // the two classes' data, each behind one pointer; defined inside the block
struct BuildLogData;

class GRIDE_COMPILE_API Workspace {
public:
    static Workspace load(const Paths &, FileSystem &, Environment &);    // the two must outlive the workspace
    // what load() found wrong. 1.20: a toolchain.json or compatibility.json that is not there or does not read is a
    // "warning" - the copy built into the block stands for it - with the reason, its line and its column
    std::vector<Problem> problems() const;
    Plan plan(const Request &) const;
    // 1.22: the project of the request and every project it reaches by its "references", in build order - a ring, a
    // reference that is not there, two projects of one name, a linked library that does not build for the target are
    // its problems. The request's configuration, target and workspaceFolder hold for every project.
    Graph graph(const Request &root) const;
    // the same for several roots - a workspace's projects, in the order listed; `common` gives the configuration and target
    Graph graph(const std::vector<std::string> &projects, const Request &common) const;
    std::vector<Listed> files(const std::string &project) const;         // every group, entry by entry
    // The same from the entries an outlook holds; `project` is still the .pro's path - the folder patterns are
    // read in, and its output and object folders, which no pattern takes from - and need not be written yet.
    std::vector<Listed> files(const std::string &project, const ProjectEntries &) const;
    // What an outlook writes (3.4). Add File: nothing where a pattern of the project already gives the file;
    // the pattern of its folder where no entry names a file of that kind there; else its name.
    EntriesChange withFile(const std::string &project, const ProjectEntries &, const std::string &group, const std::string &file) const;
    // Remove from project: a named entry is taken out; a file a pattern gives goes into "exclude".
    EntriesChange withoutFile(const std::string &project, const ProjectEntries &, const std::string &file) const;
    // A file renamed on disk: its named entry follows; a file a pattern gives needs nothing written where a pattern
    // takes its new name too, else its group takes the new name as withFile does (1.21: b.c renamed b.cpp under *.c).
    EntriesChange renamed(const std::string &project, const ProjectEntries &, const std::string &from, const std::string &to) const;
    // An existing list of names: written as patterns where nothing is lost by it, else as it is.
    EntriesChange asPatterns(const std::string &project, const ProjectEntries &) const;
    // The same done to the .pro itself (gride-plan -patterns): its "groups" rewritten, every other key as it was
    // read - but a "structAlignment" of 8, the default, which is not written (1.28). `changed` says whether the file
    // was written; `note` what to say, or why it could not be done.
    EntriesChange writeAsPatterns(const std::string &project) const;
    std::string describe() const;                          // "compile 1.1, toolchain.json as shipped; from <folder>";
                                                           // "as built in" where the file was not read (1.20)
    // settings.json's "paths" (or "build"."paths"), each value with the others' $(NAME)s and %NAME%s filled in (1.13)
    std::map<std::string, std::string> userNames() const;
    // the first of `files` that makes a project C++ - a C++ source by toolchain.json, or a .hpp .hh .hxx .h++ header -
    // or "" (1.14): the one rule the outlooks' own planners ask, as the block's plan does. "" too where a file is
    // Shalimar: its program's C stays C beside its C++
    std::string cppFileOf(const std::vector<std::string> &files) const;
    // the version of a tool toolchain.json defines, by its program's path; "" where it says none or none is asked. `said`:
    // that it is outside the versions toolchain.json takes, or "" (1.18: Black's Toolchain Check)
    std::string toolVersion(const std::string &program, std::string &said) const;
    // 1.19: the parts of an installation - the tools in `folder` ("": beside this program) and the libraries found for
    // them - that do not go together by compatibility.json's "interfaces", each pair in a sentence; none: they all do.
    // `table`: every interface with the level each part needs and has, a line each. toolVersion's `said` names such a
    // pair too, for the tool asked of.
    std::vector<std::string> compatibility(const std::string &folder, std::vector<std::string> &table) const;
    // 1.20: the same, and in `unchecked` why "none" does not say that the folder's parts go together - toolchain.json
    // or compatibility.json beside the program was not read (the parts were held to the built-in copy), or the folder
    // has no tool whose version could be told. Empty: it was checked. A caller that must know (gride-plan -compat,
    // and through it the Setup build and the compilers' gate) takes one line in it as a failure.
    std::vector<std::string> compatibility(const std::string &folder, std::vector<std::string> &table, std::vector<std::string> &unchecked) const;
    // toolchain.json's Compiler Options in order, its tabs, and the former names of options -> the names they have (1.18)
    std::vector<CompilerOption> compilerOptions(std::vector<std::string> &tabs, std::map<std::string, std::string> &aliases) const;
    // steps 6 to 8 of the design add here: settings(), compilerOptions(), tools(), change()
    Workspace(const Workspace &);
    Workspace &operator=(const Workspace &);
    ~Workspace();
private:
    friend class BuildLog;
    friend class Stamps;
    Workspace();
    WorkspaceData *data_;
};

// ---- the build log (the design's 5.1) --------------------------------------------------------------------
// Planned whole from a plan before anything runs, then filled in the plan's order whatever order the steps end
// in. The three outlooks print what these functions return and add nothing.

class GRIDE_COMPILE_API BuildLog {
public:
    BuildLog(const Workspace &, const Request &, const Plan &, const std::string &outlook, const std::string &when);
    std::string planned() const;                     // the complete log before anything runs
    std::string dryRun() const;                      // the build as a script: "DRY RUN ONLY", then every command whole -
                                                     // a plan holds every step, whatever is up to date
    void showCommands(bool onScreen);                // whether the lines handed back hold each command line (the kept
                                                     // text always does); off unless asked for (1.24)
    std::vector<std::string> begin();                // the head
    std::vector<std::string> finished(int step, int exitCode, const std::string &output, double seconds);
                                                     // a step ended: the lines now due, in order - none while an
                                                     // earlier step is still running, several once it has ended
    std::vector<std::string> finished(int step, int exitCode, const std::string &output, double seconds, int lane);
                                                     // the same, with the runner's worker that ran it, 1, 2, 3 ... -
                                                     // its lines on the screen begin "1> " (1.22). One line a file
                                                     // (1.24): a compile and its assemble together, a link by its file
    std::vector<std::string> upToDate(int step);     // a step that did not need to run
    std::vector<std::string> end(double elapsed = -1);   // the closing lines; `elapsed`: the build's seconds by the clock
                                                     // (the block reads none) - without it, the steps' own, added up
    std::string text() const;                        // everything released so far
    std::string file() const;                        // obj\<Config>\<Target>\<project>.build.log
    int errors() const;
    int warnings() const;
    ~BuildLog();
private:
    BuildLog(const BuildLog &);
    BuildLog &operator=(const BuildLog &);
    BuildLogData *data_;
};

// ---- which steps need to run (the design's section 5) ---------------------------------------------------
// A step is up to date when its stamp is the one of its last run that succeeded, what it writes is there, and
// nothing it reads is newer than what it writes. The stamps are kept beside the objects, in <project>.stamps.
// Asked in the plan's order: a step that ran rewrites what the next one reads.

struct StampsData;

class GRIDE_COMPILE_API Stamps {
public:
    Stamps(const Workspace &, const Request &, const Plan &);
    bool upToDate(int step) const;
    void ran(int step, bool succeeded);              // remembered when it succeeded, forgotten when it failed
    void save();
    ~Stamps();
private:
    Stamps(const Stamps &);
    Stamps &operator=(const Stamps &);
    StampsData *data_;
};

GRIDE_COMPILE_API const char *version();          // GRIDE_COMPILE_VERSION, as the DLL was built

// 1.20: "toolchain.json" or "compatibility.json" as the block carries it - the file of the build this DLL is of, its
// bytes as they were; "" for any other name. Workspace::load takes it itself where the file beside the program is not
// there or does not read; this is for a caller with a reader of its own (Black's and Grey's of toolchain.json), which
// may do the same.
GRIDE_COMPILE_API std::string builtInDefinitions(const std::string &name);

// One command line from a program and its arguments, by Windows' own quoting rules: the one place a plan's
// argv becomes text. splitCommandLine is its inverse.
GRIDE_COMPILE_API std::string windowsCommandLine(const std::string &program, const std::vector<std::string> &argv);
GRIDE_COMPILE_API std::vector<std::string> splitCommandLine(const std::string &line);

// **A workspace's list** (1.22): the projects a .grws lists that the block can plan (.pro, .pjt), full paths, in its
// order, and its "startup" project's path ("" for none); what it lists besides (Visual Studio's, CCS 7.4's) is named in
// `skipped`, as written. False, with `problem` said, when the file cannot be read or is no JSON object. For
// gride-plan and the tests; Black keeps its own reader.
GRIDE_COMPILE_API bool workspaceProjects(const std::string &grws, std::vector<std::string> &projects, std::string &active,
                                         std::vector<std::string> &skipped, std::string &problem);

// A project's text as the block reads it (1.9): a .pro's as it is; a Code Composer Studio 3.x project's (.pjt) as the
// .pro it means, with what GRIDE does not honour of it in `notes`. False, with `problem` said, when it cannot be
// read. An outlook opens a .pjt from this as a read-only project, and the block plans its builds from the .pjt.
GRIDE_COMPILE_API bool projectAsPro(const std::string &file, std::string &text, std::vector<std::string> &notes, std::string &problem);
// The same with GRIDE's own changes to a .pjt laid over it (1.17): `edits` is the JSON of the "edits" an outlook holds
// for the project (readCcsEdits below), "" for none -
//   { "files": { "add": [...], "remove": [...] },
//     "configurations": { "Debug": { "includes": { "add": [...], "remove": [...] }, "defines": { "add", "remove" },
//                                    "options": { "cpp11.opt": "-O1" }, "exclude": { "add": [...], "remove": [...] },
//                                    "libraries": { "add", "remove" } },
//                         "Release": { ... } } }
// Paths are the project folder's, '/' between folders, or absolute; one is the same as another where both name one
// place (case aside). A list is CCS's less its "remove", then its "add" not already there; "exclude"'s "add" leaves a
// file out of that configuration, its "remove" builds one CCS leaves out. What the edits name that is not there is said.
GRIDE_COMPILE_API bool projectAsPro(const std::string &file, const std::string &edits, std::string &text, std::vector<std::string> &notes,
                                    std::string &problem);

// **Where GRIDE keeps its changes to a CCS project** (1.17, the user's "file beside the project"): one file in the
// project's own folder, read and written by the three outlooks and read by the block - CCS's own files are never
// written, and GRIDE writes nothing there but inside its .gride folder, where it builds too:
//   <folder>\.gride\edits.json              a CCS 7.4 / 5.5 project (`project`: its folder or its .project)
//   <folder>\.gride\<name>.edits.json       a CCS 3.x project (`project`: its .pjt), a folder holding more than one
//   { "gride": "ccs-edits", "project": "<name>", "kind": "ccs7" | "ccs3", "edits": { ...the shape above... } }
// The project's name and kind say whose the file is: a copy brought from another project is not taken.
GRIDE_COMPILE_API std::string ccsEditsFile(const std::string &project);
// The edits the file holds, as JSON ("" when there is no file, or it holds none). False, with `problem` said, when the
// file is there and cannot be taken - not JSON, not GRIDE's, another project's: CCS's own values then stand. `name`
// "" takes any project's name.
GRIDE_COMPILE_API bool readCcsEdits(const std::string &project, const std::string &name, const std::string &kind, std::string &edits,
                                    std::string &problem);
// The edits into the file: written only when what it would hold differs from what it holds; taken away when the edits
// are none ("" or "{}"; the .gride folder stays). A file there that cannot be taken is never overwritten: it is kept
// as <file>.bad first. `said` is what was done ("" for nothing); false, with `problem` said, when the folder cannot
// be written - the change is then the outlook's until it closes.
GRIDE_COMPILE_API bool writeCcsEdits(const std::string &project, const std::string &name, const std::string &kind, const std::string &edits,
                                     std::string &said, std::string &problem);

}}

#endif // RC_INVOKED

#endif
