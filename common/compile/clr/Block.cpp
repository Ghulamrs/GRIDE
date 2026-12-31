// =============================================================================
//  Block.cpp - the bridge of the C++/CLI outlooks (Black, Grey) to compile.dll: the one file of an outlook that
//  includes the block's header. Each outlook's project compiles this file and delay-loads the DLL, so the outlook
//  starts without it; Block::Problem says why the block cannot be used, and nothing below touches the DLL while
//  it does.
// =============================================================================
#include <string>
#include <vector>

#include "../gride_compile.h"

#include "Block.h"

using namespace System;
using namespace System::Collections::Generic;
using namespace System::IO;

namespace GrideBlock {

    namespace bc = gride::compile;

    namespace {

        std::string Narrow(String^ s)
        {
            if (String::IsNullOrEmpty(s)) return std::string();
            array<Byte>^ bytes = System::Text::Encoding::UTF8->GetBytes(s);
            if (bytes->Length == 0) return std::string();
            pin_ptr<Byte> p = &bytes[0];
            return std::string(reinterpret_cast<const char *>(p), static_cast<size_t>(bytes->Length));
        }

        String^ Wide(const std::string &s)
        {
            if (s.empty()) return String::Empty;
            array<Byte>^ bytes = gcnew array<Byte>(static_cast<int>(s.size()));
            System::Runtime::InteropServices::Marshal::Copy(IntPtr(const_cast<char *>(s.data())), bytes, 0, bytes->Length);
            return System::Text::Encoding::UTF8->GetString(bytes);
        }

        List<String^>^ Lines(const std::vector<std::string> &lines)
        {
            List<String^>^ r = gcnew List<String^>();
            for (size_t i = 0; i < lines.size(); ++i) r->Add(Wide(lines[i]));
            return r;
        }

        String^ AppFolder()
        {
            try { return Path::GetDirectoryName(System::Reflection::Assembly::GetEntryAssembly()->Location); }
            catch (Exception^) { return AppDomain::CurrentDomain->BaseDirectory; }
        }

        // the files every call reads: the installed layout, with the settings file the outlook loaded (compile 1.16)
        bc::Paths PathsOf(const std::string &whose)
        {
            bc::Paths paths = bc::defaultPaths(Narrow(AppFolder()), whose);
            if (!String::IsNullOrEmpty(Block::SettingsFile)) paths.settings = Narrow(Block::SettingsFile);
            return paths;
        }

        // the DLL's own word for itself; in a function of its own so that a DLL that cannot be loaded fails here
        String^ DllVersion() { return Wide(bc::version()); }
    }

    String^ Block::Problem::get()
    {
        if (looked) return problem;
        looked = true;
        problem = nullptr;
        String^ dll = Path::Combine(AppFolder(), "compile.dll");
        if (!File::Exists(dll)) { problem = "compile.dll is not beside GRIDE.exe (" + dll + ")"; return problem; }
        try
        {
            String^ theirs = DllVersion();
            if (theirs != GRIDE_COMPILE_VERSION)
                problem = "compile.dll is not the one this GRIDE.exe was built with: it says \"" + theirs + "\", and \"" GRIDE_COMPILE_VERSION "\" is wanted";
        }
        catch (Exception^ ex) { problem = "compile.dll could not be loaded: " + ex->Message; }
        return problem;
    }

    String^ Block::Version::get() { return Problem == nullptr ? DllVersion() : String::Empty; }

    // from the header this GRIDE.exe was compiled against, not from the DLL: nothing of the DLL is touched
    String^ Block::Expected::get() { return GRIDE_COMPILE_VERSION; }

    BlockPlan^ Block::Plan(String^ project, String^ configuration, String^ arch, BlockAction action, String^ file,
                           bool native, String^ workspaceFolder, bool showCommands, String^ outlook)
    {
        return Plan(project, configuration, arch, action, file, native, workspaceFolder, showCommands, outlook, nullptr);
    }

    BlockPlan^ Block::Plan(String^ project, String^ configuration, String^ arch, BlockAction action, String^ file,
                           bool native, String^ workspaceFolder, bool showCommands, String^ outlook, String^ edits)
    {
        return Plan(project, configuration, arch, action, file, native, workspaceFolder, showCommands, outlook, edits, false);
    }

    BlockPlan^ Block::Plan(String^ project, String^ configuration, String^ arch, BlockAction action, String^ file,
                           bool native, String^ workspaceFolder, bool showCommands, String^ outlook, String^ edits, bool withReferences)
    {
        if (Problem != nullptr) return nullptr;
        // whose old settings keys are read first: the outlook's own - the head's word before the number
        String^ whose = String::IsNullOrEmpty(outlook) ? String::Empty : outlook->Split(L' ')[0];
        bc::Paths paths = PathsOf(Narrow(whose));
        bc::Workspace workspace = bc::Workspace::load(paths, bc::systemFileSystem(), bc::systemEnvironment());
        bc::Request request;
        request.project = Narrow(project);
        request.configuration = Narrow(configuration);
        request.target = Narrow(arch);
        request.action = action == BlockAction::Rebuild ? bc::Rebuild : action == BlockAction::Clean ? bc::Clean
                       : action == BlockAction::CompileFile ? bc::CompileFile : bc::Build;
        request.file = Narrow(file);
        request.native = native;
        request.workspaceFolder = Narrow(workspaceFolder);
        request.edits = Narrow(edits);
        request.withReferences = withReferences;

        bc::Plan *plan = new bc::Plan(workspace.plan(request));
        BlockPlan^ r = gcnew BlockPlan();
        r->plan = plan;
        bc::BuildLog *log = new bc::BuildLog(workspace, request, *plan, Narrow(outlook), Narrow(DateTime::Now.ToString("dd-MM-yyyy HH:mm:ss")));
        log->showCommands(showCommands);
        r->log = log;
        r->stamps = new bc::Stamps(workspace, request, *plan);

        r->Steps = gcnew List<BlockStep^>();
        for (size_t i = 0; i < plan->steps.size(); ++i)
        {
            const bc::Step &s = plan->steps[i];
            BlockStep^ b = gcnew BlockStep();
            b->Kind = Wide(s.kind);
            b->Tool = Wide(s.tool);
            b->Program = Wide(s.program);
            b->CommandLine = Wide(bc::windowsCommandLine(s.program, s.argv));
            {
                // the arguments alone, for a runner that takes the program and its arguments apart
                std::string whole = bc::windowsCommandLine(s.program, s.argv), alone = bc::windowsCommandLine(s.program, std::vector<std::string>());
                b->Arguments = Wide(whole.size() > alone.size() ? whole.substr(alone.size() + 1) : std::string());
            }
            b->Directory = Wide(s.directory);
            b->Environment = gcnew List<String^>();
            for (size_t k = 0; k < s.environment.size(); ++k) b->Environment->Add(Wide(s.environment[k].first + "=" + s.environment[k].second));
            b->Outputs = Lines(s.outputs);
            b->Shown = Wide(s.shown);
            b->Source = s.inputs.empty() ? String::Empty : Wide(s.inputs[0]);
            b->Utf8 = s.encoding == "utf-8";
            b->Wave = s.wave;
            r->Steps->Add(b);
        }
        r->Problems = gcnew List<BlockProblem^>();
        for (size_t i = 0; i < plan->problems.size(); ++i)
        {
            BlockProblem^ p = gcnew BlockProblem();
            p->Severity = Wide(plan->problems[i].severity);
            p->File = Wide(plan->problems[i].file);
            p->Text = Wide(plan->problems[i].text);
            r->Problems->Add(p);
        }
        r->Cleans = Lines(plan->cleans);
        r->CleanFiles = Lines(plan->cleanFiles);
        r->Runnable = plan->runnable();
        r->AsksNative = plan->asksNative;
        r->Program = Wide(plan->program);
        r->ObjectFolder = Wide(plan->objectFolder);
        r->OutputFolder = Wide(plan->outputFolder);
        r->LogFile = Wide(log->file());
        return r;
    }

    // ---- a project's files by pattern (design 3.4) ----

    namespace {

        bc::ProjectEntries Held(BlockEntries^ held)
        {
            bc::ProjectEntries e;
            if (held == nullptr) return e;
            for (int g = 0; g < held->Groups->Count; ++g)
            {
                bc::FileGroup made;
                made.name = Narrow(held->Groups[g]);
                if (g < held->Entries->Count && held->Entries[g] != nullptr)
                    for each (String^ entry in held->Entries[g]) made.entries.push_back(Narrow(entry));
                e.groups.push_back(made);
            }
            for each (String^ x in held->Exclude) e.exclude.push_back(Narrow(x));
            return e;
        }

        BlockEntries^ Answer(const bc::EntriesChange &c)
        {
            BlockEntries^ r = gcnew BlockEntries();
            for (size_t g = 0; g < c.entries.groups.size(); ++g) r->Add(Wide(c.entries.groups[g].name), Lines(c.entries.groups[g].entries));
            r->Exclude = Lines(c.entries.exclude);
            r->Changed = c.changed;
            r->Note = Wide(c.note);
            return r;
        }

        // the workspace these calls ask: toolchain.json says which languages are compiled as one run
        bc::Workspace Loaded()
        {
            return bc::Workspace::load(PathsOf(std::string()), bc::systemFileSystem(), bc::systemEnvironment());
        }
    }

    // ---- the graph of references (compile 1.22) ----

    namespace {

        BlockGraph^ GraphOf(const bc::Graph &g)
        {
            BlockGraph^ r = gcnew BlockGraph();
            r->Projects = gcnew List<BlockGraphProject^>();
            for (size_t i = 0; i < g.order.size(); ++i)
            {
                const bc::GraphProject &p = g.order[i];
                BlockGraphProject^ b = gcnew BlockGraphProject();
                b->Project = Wide(p.project);
                b->Name = Wide(p.name);
                b->Kind = Wide(p.kind);
                b->Output = Wide(p.output);
                b->Builds = p.builds;
                b->Level = p.level;
                b->References = gcnew List<BlockGraphReference^>();
                for (size_t k = 0; k < p.references.size(); ++k)
                {
                    BlockGraphReference^ ref = gcnew BlockGraphReference();
                    ref->Project = Wide(p.references[k].project);
                    ref->Link = p.references[k].link;
                    b->References->Add(ref);
                }
                r->Projects->Add(b);
            }
            r->Problems = gcnew List<BlockProblem^>();
            for (size_t i = 0; i < g.problems.size(); ++i)
            {
                BlockProblem^ p = gcnew BlockProblem();
                p->Severity = Wide(g.problems[i].severity);
                p->File = Wide(g.problems[i].file);
                p->Text = Wide(g.problems[i].text);
                r->Problems->Add(p);
            }
            r->Usable = g.usable();
            return r;
        }

        bc::Request GraphRequest(String^ configuration, String^ arch, String^ workspaceFolder)
        {
            bc::Request request;
            request.configuration = Narrow(configuration);
            request.target = Narrow(arch);
            request.workspaceFolder = Narrow(workspaceFolder);
            return request;
        }
    }

    BlockGraph^ Block::Graph(String^ project, String^ configuration, String^ arch, String^ workspaceFolder)
    {
        if (Problem != nullptr) return nullptr;
        bc::Request request = GraphRequest(configuration, arch, workspaceFolder);
        request.project = Narrow(project);
        return GraphOf(Loaded().graph(request));
    }

    BlockGraph^ Block::Graph(IEnumerable<String^>^ projects, String^ configuration, String^ arch, String^ workspaceFolder)
    {
        if (Problem != nullptr) return nullptr;
        std::vector<std::string> roots;
        if (projects != nullptr)
            for each (String^ p in projects) roots.push_back(Narrow(p));
        return GraphOf(Loaded().graph(roots, GraphRequest(configuration, arch, workspaceFolder)));
    }

    List<BlockListed^>^ Block::Files(String^ project, BlockEntries^ held)
    {
        if (Problem != nullptr) return nullptr;
        bc::Workspace w = Loaded();
        std::vector<bc::Listed> listed = held == nullptr ? w.files(Narrow(project)) : w.files(Narrow(project), Held(held));
        List<BlockListed^>^ r = gcnew List<BlockListed^>();
        for (size_t i = 0; i < listed.size(); ++i)
        {
            BlockListed^ l = gcnew BlockListed();
            l->Group = Wide(listed[i].group);
            l->Entry = Wide(listed[i].entry);
            l->Pattern = listed[i].pattern;
            l->Files = Lines(listed[i].files);
            r->Add(l);
        }
        return r;
    }

    BlockEntries^ Block::WithFile(String^ project, BlockEntries^ held, String^ group, String^ file)
    {
        if (Problem != nullptr) return nullptr;
        return Answer(Loaded().withFile(Narrow(project), Held(held), Narrow(group), Narrow(file)));
    }

    BlockEntries^ Block::WithoutFile(String^ project, BlockEntries^ held, String^ file)
    {
        if (Problem != nullptr) return nullptr;
        return Answer(Loaded().withoutFile(Narrow(project), Held(held), Narrow(file)));
    }

    BlockEntries^ Block::Renamed(String^ project, BlockEntries^ held, String^ from, String^ to)
    {
        if (Problem != nullptr) return nullptr;
        return Answer(Loaded().renamed(Narrow(project), Held(held), Narrow(from), Narrow(to)));
    }

    System::Collections::Generic::Dictionary<String^, String^>^ Block::UserNames()
    {
        System::Collections::Generic::Dictionary<String^, String^>^ r = gcnew System::Collections::Generic::Dictionary<String^, String^>();
        if (Problem != nullptr) return r;
        std::map<std::string, std::string> names = Loaded().userNames();
        for (std::map<std::string, std::string>::const_iterator it = names.begin(); it != names.end(); ++it) r[Wide(it->first)] = Wide(it->second);
        return r;
    }

    String^ Block::CppFileOf(System::Collections::Generic::IEnumerable<String^>^ files)
    {
        if (Problem != nullptr || files == nullptr) return nullptr;
        std::vector<std::string> all;
        for each (String^ f in files) all.push_back(Narrow(f));
        std::string found = Loaded().cppFileOf(all);
        return found.empty() ? nullptr : Wide(found);
    }

    // the bytes are the file's, UTF-8; a byte-order mark is no part of the text
    String^ Block::BuiltInDefinitions(String^ name)
    {
        if (Problem != nullptr || String::IsNullOrEmpty(name)) return nullptr;
        String^ text = Wide(bc::builtInDefinitions(Narrow(name)));
        if (text->Length > 0 && text[0] == L'\xFEFF') text = text->Substring(1);
        return text->Length == 0 ? nullptr : text;
    }

    // from the header, as Expected is: nothing of the DLL is touched
    String^ Block::Number::get() { return GRIDE_COMPILE_NUMBER; }

    String^ Block::ToolVersion(String^ program, String^% said)
    {
        said = String::Empty;
        if (Problem != nullptr || String::IsNullOrEmpty(program)) return String::Empty;
        std::string why, version = Loaded().toolVersion(Narrow(program), why);
        said = Wide(why);
        return Wide(version);
    }

    BlockEntries^ Block::AsPatterns(String^ project, BlockEntries^ held)
    {
        if (Problem != nullptr) return nullptr;
        return Answer(Loaded().asPatterns(Narrow(project), Held(held)));
    }

    String^ Block::ProjectText(String^ project, List<String^>^ notes) { return ProjectText(project, nullptr, notes); }

    String^ Block::ProjectText(String^ project, String^ edits, List<String^>^ notes)
    {
        if (Problem != nullptr) return nullptr;
        std::string text, problem;
        std::vector<std::string> said;
        if (!bc::projectAsPro(Narrow(project), Narrow(edits), text, said, problem)) throw gcnew IOException(Wide(problem));
        if (notes != nullptr) notes->AddRange(Lines(said));
        return Wide(text);
    }

    String^ Block::CcsEditsFile(String^ project)
    {
        if (Problem != nullptr) return nullptr;
        return Wide(bc::ccsEditsFile(Narrow(project)));
    }

    String^ Block::ReadCcsEdits(String^ project, String^ name, String^ kind, String^% problem)
    {
        problem = nullptr;
        if (Problem != nullptr) { problem = Problem; return nullptr; }
        std::string edits, why;
        if (!bc::readCcsEdits(Narrow(project), Narrow(name), Narrow(kind), edits, why)) { problem = Wide(why); return nullptr; }
        return Wide(edits);
    }

    bool Block::WriteCcsEdits(String^ project, String^ name, String^ kind, String^ edits, String^% said, String^% problem)
    {
        said = String::Empty; problem = nullptr;
        if (Problem != nullptr) { problem = Problem; return false; }
        std::string done, why;
        bool ok = bc::writeCcsEdits(Narrow(project), Narrow(name), Narrow(kind), Narrow(edits), done, why);
        said = Wide(done);
        if (!ok) problem = Wide(why);
        return ok;
    }

    BlockPlan::!BlockPlan()
    {
        delete static_cast<bc::Stamps *>(stamps); stamps = nullptr;
        delete static_cast<bc::BuildLog *>(log); log = nullptr;
        delete static_cast<bc::Plan *>(plan); plan = nullptr;
    }

    void BlockPlan::WriteFiles()
    {
        const bc::Plan &p = *static_cast<bc::Plan *>(plan);
        try
        {
            if (!String::IsNullOrEmpty(OutputFolder)) System::IO::Directory::CreateDirectory(OutputFolder);
            if (!String::IsNullOrEmpty(ObjectFolder)) System::IO::Directory::CreateDirectory(ObjectFolder);
        }
        catch (Exception^) { }     // a folder that cannot be made: the first tool to write there says so
        for (size_t i = 0; i < p.files.size(); ++i) bc::systemFileSystem().write(p.files[i].first, p.files[i].second);
    }

    List<String^>^ BlockPlan::Begin() { return Lines(static_cast<bc::BuildLog *>(log)->begin()); }

    List<String^>^ BlockPlan::Finished(int step, int exitCode, String^ output, double seconds)
    {
        return Lines(static_cast<bc::BuildLog *>(log)->finished(step, exitCode, Narrow(output), seconds));
    }

    List<String^>^ BlockPlan::Finished(int step, int exitCode, String^ output, double seconds, int lane)
    {
        return Lines(static_cast<bc::BuildLog *>(log)->finished(step, exitCode, Narrow(output), seconds, lane));
    }

    List<String^>^ BlockPlan::UpToDate(int step) { return Lines(static_cast<bc::BuildLog *>(log)->upToDate(step)); }
    List<String^>^ BlockPlan::End(double elapsedSeconds) { return Lines(static_cast<bc::BuildLog *>(log)->end(elapsedSeconds)); }
    String^ BlockPlan::DryRun() { return Wide(static_cast<bc::BuildLog *>(log)->dryRun()); }

    bool BlockPlan::IsUpToDate(int step) { return static_cast<bc::Stamps *>(stamps)->upToDate(step); }
    void BlockPlan::Ran(int step, bool succeeded) { static_cast<bc::Stamps *>(stamps)->ran(step, succeeded); }
    void BlockPlan::SaveStamps() { static_cast<bc::Stamps *>(stamps)->save(); }
}
