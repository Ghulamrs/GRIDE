// =============================================================================
//  Block.h - the bridge of the C++/CLI outlooks (Black, Grey) to the block, compile.dll (common\compile,
//  common\Common_Compilation_Design.md).
//  The block plans a build - which tools, which command lines, in which order, and the build's log - and never
//  runs one. This header is managed only: Block.cpp is the one file of an outlook that includes gride_compile.h.
// =============================================================================
#pragma once

namespace GrideBlock {

    using namespace System;
    using namespace System::Collections::Generic;

    public ref class BlockStep
    {
    public:
        property String^ Kind;                  // compile | assemble | link
        property String^ Tool;                  // toolchain.json's id: c90, masm, link ...
        property String^ Program;
        property String^ CommandLine;           // the program and its arguments, quoted as Windows wants them
        property String^ Arguments;             // the arguments alone, quoted the same
        property String^ Directory;
        property List<String^>^ Environment;    // "NAME=value", this step's own
        property List<String^>^ Outputs;
        property String^ Shown;                 // what it is about: main.c
        property String^ Source;                // the file it reads first: a message that names no file is about this one
        property bool Utf8;                     // the tool writes UTF-8 (else the console's code page)
        property int Wave;                      // steps of one wave may run together
    };

    public ref class BlockProblem
    {
    public:
        property String^ Severity;              // error | warning | note
        property String^ File;
        property String^ Text;
    };

    // the block's actions Black asks for
    public enum class BlockAction { Build, Rebuild, Clean, CompileFile };

    // One planned build: its steps, its log and its stamps. Made by Block::Plan; holds the block's own records
    // until it is disposed of.
    public ref class BlockPlan
    {
    public:
        property List<BlockStep^>^ Steps;
        property List<BlockProblem^>^ Problems;
        property List<String^>^ Cleans;         // Clean and Rebuild: the folders to empty first
        property List<String^>^ CleanFiles;     // and the files to delete: the project's own in a shared folder (1.27)
        property bool Runnable;                 // no error among the problems
        property bool AsksNative;
        property String^ Program;               // what the link writes, or ""
        property String^ ObjectFolder;
        property String^ OutputFolder;
        property String^ LogFile;

        void WriteFiles();                      // the files the plan has written for a tool (ti-link.cmd), and the folders

        // the build log (design 5.1): the lines now due, to be printed as they are
        List<String^>^ Begin();
        List<String^>^ Finished(int step, int exitCode, String^ output, double seconds);
        List<String^>^ Finished(int step, int exitCode, String^ output, double seconds, int lane);   // lane: the worker, 1, 2 ... ("1> ")
        List<String^>^ UpToDate(int step);
        List<String^>^ End(double elapsedSeconds);
        String^ DryRun();                       // "DRY RUN ONLY", then every command of a full build, written whole

        // which steps need to run (design 5, "Up to date")
        bool IsUpToDate(int step);
        void Ran(int step, bool succeeded);
        void SaveStamps();

        ~BlockPlan() { this->!BlockPlan(); }
        !BlockPlan();
    internal:
        BlockPlan() { plan = nullptr; log = nullptr; stamps = nullptr; }
        void *plan;                             // gride::compile::Plan
        void *log;                              // gride::compile::BuildLog
        void *stamps;                           // gride::compile::Stamps
    };

    // one entry of a group and the files it gave (design 3.4)
    public ref class BlockListed
    {
    public:
        property String^ Group;
        property String^ Entry;                 // as written: a name, or a pattern
        property bool Pattern;
        property List<String^>^ Files;          // relative to the project, '/' between folders, in build order
    };

    // The groups of a project as an outlook holds them - the names in order, each one's entries as written - and
    // its "exclude". Given to the block, and the block's answer: Changed says whether there is anything to write,
    // Note is one line for Output or "".
    public ref class BlockEntries
    {
    public:
        BlockEntries() { Groups = gcnew List<String^>(); Entries = gcnew List<List<String^>^>(); Exclude = gcnew List<String^>(); Note = String::Empty; }
        property List<String^>^ Groups;
        property List<List<String^>^>^ Entries; // one list a group, in the groups' order
        property List<String^>^ Exclude;
        property bool Changed;
        property String^ Note;
        void Add(String^ group, List<String^>^ entries) { Groups->Add(group); Entries->Add(entries); }
    };
    // **The graph of references** (compile 1.22, the workspace design's 4.3): one project of it, dependencies first
    public ref class BlockGraphReference
    {
    public:
        property String^ Project;               // the .pro it names, full path
        property bool Link;                     // false: build order only ("link": false)
    };

    public ref class BlockGraphProject
    {
    public:
        property String^ Project;               // the .pro, full path
        property String^ Name;
        property String^ Kind;                  // program | library
        property String^ Output;                // what its build writes for the configuration and target asked, "" for none
        property bool Builds;                   // false: it does not build for this target
        property List<BlockGraphReference^>^ References;     // its own, as written - those that are not there too
        property int Level;                     // 0: uses nothing; else one more than the highest level it uses
    };

    public ref class BlockGraph
    {
    public:
        property List<BlockGraphProject^>^ Projects;          // dependencies first; the roots last
        property List<BlockProblem^>^ Problems;               // a ring, a reference not there, two of one name, a linked library not built for the target
        property bool Usable;                   // no error among the problems: the projects may be built in this order
    };

    public ref class Block abstract sealed
    {
    public:
        // why the block cannot be used - compile.dll is not beside GRIDE.exe, or is not the one this GRIDE.exe was
        // built with - or null. Asked before anything else: nothing of the DLL is touched while this is not null.
        static property String^ Problem { String^ get(); }
        static property String^ Version { String^ get(); }      // what the DLL beside GRIDE.exe says, or "" when it cannot be used
        static property String^ Expected { String^ get(); }     // the one this GRIDE.exe was built with: "compile 1.0 - plans GRIDE's build commands"

        // The settings file the outlook loaded, which every call reads (compile 1.16, the audit's I6): in a portable copy the
        // settings.json beside GRIDE.exe. Null or empty: %APPDATA%\GRIDE\settings.json, as before. Set by the outlook when
        // it loads its settings; nothing of the DLL is touched by setting it.
        static property String^ SettingsFile;

        // a plan for one project; `outlook` is the head's last word ("Black 1.5.0"), `arch` toolchain.json's
        static BlockPlan^ Plan(String^ project, String^ configuration, String^ arch, BlockAction action, String^ file,
                               bool native, String^ workspaceFolder, bool showCommands, String^ outlook);
        // the same for a CCS 3.x project with GRIDE's own changes to it, the JSON of its "edits" in the workspace (compile 1.17)
        static BlockPlan^ Plan(String^ project, String^ configuration, String^ arch, BlockAction action, String^ file,
                               bool native, String^ workspaceFolder, bool showCommands, String^ outlook, String^ edits);
        // the same, for a caller that builds the graph itself (compile 1.22): `withReferences` true - a library a
        // reference makes that is not built yet is no error, as the caller builds it first
        static BlockPlan^ Plan(String^ project, String^ configuration, String^ arch, BlockAction action, String^ file,
                               bool native, String^ workspaceFolder, bool showCommands, String^ outlook, String^ edits, bool withReferences);

        // **The graph of references** (compile 1.22): the project and every project it reaches by its "references",
        // or the same for several - a workspace's projects, in its list's order - in build order, with its problems.
        // It reads .pro files and runs nothing. Null when the block cannot be used.
        static BlockGraph^ Graph(String^ project, String^ configuration, String^ arch, String^ workspaceFolder);
        static BlockGraph^ Graph(IEnumerable<String^>^ projects, String^ configuration, String^ arch, String^ workspaceFolder);


        // A project's files by pattern (design 3.4): the outlooks expand no pattern themselves. Each is null when the
        // block cannot be used. `held` is what the outlook's own model has, which may be ahead of the .pro.
        static List<BlockListed^>^ Files(String^ project, BlockEntries^ held);
        static BlockEntries^ WithFile(String^ project, BlockEntries^ held, String^ group, String^ file);      // Add File
        static BlockEntries^ WithoutFile(String^ project, BlockEntries^ held, String^ file);                  // Remove from project
        static BlockEntries^ Renamed(String^ project, BlockEntries^ held, String^ from, String^ to);          // a file renamed on disk
        static BlockEntries^ AsPatterns(String^ project, BlockEntries^ held);                                 // a list of names, on a save
        // settings.json's "paths", filled in (compile 1.13): what a CCS project's ${NAME} is looked up in; empty, never null
        static System::Collections::Generic::Dictionary<String^, String^>^ UserNames();
        // the first of the files that makes a project C++, or null (compile 1.14): the one rule of the three planners
        static String^ CppFileOf(System::Collections::Generic::IEnumerable<String^>^ files);
        // the version of a tool, by its program's path, "" where toolchain.json asks none; `said`: that it is outside the
        // versions toolchain.json takes, else "" (compile 1.18)
        static String^ ToolVersion(String^ program, String^% said);
        // "toolchain.json" or "compatibility.json" as compile.dll carries it (compile 1.20): the text of the file of the
        // build the DLL is of, for an outlook's own reader of toolchain.json where the file beside GRIDE.exe is not there
        // or does not read. Null when the block cannot be used or it carries no file of that name.
        static String^ BuiltInDefinitions(String^ name);
        static property String^ Number { String^ get(); }       // "1.20", for the warning that says whose copy is in use

        // A project's text as the block reads it: a .pro's as it is, a CCS 3.x .pjt's as the .pro it means, and what
        // GRIDE does not honour of a .pjt added to `notes`. Null when the block cannot be used; an IOException when
        // the file cannot be read as a project.
        static String^ ProjectText(String^ project, List<String^>^ notes);
        // the same with GRIDE's own changes to a .pjt laid over it: `edits` the JSON of its "edits" (compile 1.17), null for none
        static String^ ProjectText(String^ project, String^ edits, List<String^>^ notes);

        // **GRIDE's changes to a CCS project, in the file beside it** (compile 1.17, gride_compile.h's ccsEditsFile):
        // <folder>\.gride\edits.json, a .pjt's <folder>\.gride\<name>.edits.json. `kind`: "ccs7" or "ccs3".
        static String^ CcsEditsFile(String^ project);
        // the edits' JSON, "" for none; null, with `problem` said, when the file is there and cannot be taken (CCS's
        // own values then stand)
        static String^ ReadCcsEdits(String^ project, String^ name, String^ kind, String^% problem);
        // written where they differ, taken away when none ("" or "{}"); one there that cannot be taken is kept as
        // .bad first. `said`: what was done, "" for nothing. False, with `problem` said, when it cannot be written
        static bool WriteCcsEdits(String^ project, String^ name, String^ kind, String^ edits, String^% said, String^% problem);
    private:
        static String^ problem;
        static bool looked;
    };
}
