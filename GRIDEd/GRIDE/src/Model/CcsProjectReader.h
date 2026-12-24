// =============================================================================
//  CcsProjectReader.h - import of Code Composer Studio 7.4 / 5.5 projects
//
//  CCS is Eclipse based. A project folder holds three XML files:
//     .project      Eclipse: project name, linked resources
//     .cproject     CDT: build configurations, include paths, defines, libs
//     .ccsproject   TI: device variant, code-generation tools version
//  CcsReading reads them as White does (every option mapped, named as GRIDE's own
//  instead, or unsupported; TI's definitions for what CCS left unstored); this
//  turns the reading into an in-memory GrideProject (Kind = "ccs7", IsReadOnly =
//  true: its own files are never written). GRIDE's own changes to it - include
//  folders, defines, libraries, Compiler Options, its files and their exclusions -
//  are kept beside it (.gride\edits.json) and laid over it (CcsEdits.h); CcsBase is the project
//  as the CCS files alone say it, which they are measured against.
// =============================================================================
#pragma once
#include "GrideProject.h"
#include "CcsReading.h"

namespace Gride { namespace Model {

    using namespace System::Xml;
    using namespace Gride::Core;

    public ref class CcsProjectReader abstract sealed
    {
    public:
        // pathOrFolder may be the project folder, its .project or its .ccsproject
        static String^ ResolveFolder(String^ pathOrFolder)
        {
            if (String::IsNullOrEmpty(pathOrFolder)) return nullptr;
            if (Directory::Exists(pathOrFolder)) return Path::GetFullPath(pathOrFolder);
            if (File::Exists(pathOrFolder)) return Path::GetDirectoryName(Path::GetFullPath(pathOrFolder));
            return nullptr;
        }

        static bool IsCcsProject(String^ pathOrFolder)
        {
            String^ dir = ResolveFolder(pathOrFolder);
            if (dir == nullptr) return false;
            return File::Exists(Path::Combine(dir, ".project")) &&
                   (File::Exists(Path::Combine(dir, ".ccsproject")) || File::Exists(Path::Combine(dir, ".cproject")));
        }

        // a CCS workspace folder (.metadata), which is not a project: its members open one at a time
        static bool IsCcsWorkspace(String^ folder) { return CcsWorkspace::IsWorkspace(folder); }

        // cgToolRoot = the CCS root (or the compiler directory) from GRIDE settings (may be empty)
        static GrideProject^ Read(String^ pathOrFolder, String^ cgToolRoot)
        {
            String^ dir = ResolveFolder(pathOrFolder);
            if (dir == nullptr || !IsCcsProject(dir))
                throw gcnew IOException("Not a Code Composer Studio project: " + pathOrFolder);

            // the workspace the folder is registered in, for WORKSPACE_LOC, path variables and build macros
            CcsWorkspace^ ws = nullptr;
            String^ wsDir = CcsWorkspace::WorkspaceOf(dir);
            if (wsDir->Length > 0) { String^ error; ws = CcsWorkspace::Read(wsDir, error); }
            // settings.json's "paths", read again for each project: a name added there is taken at the next open
            try { CcsReading::UserNames = GrideBlock::Block::UserNames(); } catch (Exception^) { CcsReading::UserNames = nullptr; }
            CcsReading^ r = CcsReading::Read(dir, cgToolRoot, ws);
            GrideProject^ p = FromReading(r, dir);
            p->CcsBase = FromReading(r, dir);
            return p;
        }

        // the reading as a project, as the CCS files alone say it
        static GrideProject^ FromReading(CcsReading^ r, String^ dir)
        {
            GrideProject^ p = gcnew GrideProject();
            p->Kind = "ccs7";
            p->IsReadOnly = true;
            p->FilePath = Path::Combine(dir, ".project");
            p->Name = r->Name;
            p->Template = r->CcsVersion->Length == 0 ? "CCS 5.5 project" : "CCS 7.4 project";
            p->Targets->Add(Target::C6747);
            p->Ccs = gcnew CcsInfo();
            p->Ccs->DeviceVariant = r->Device;
            p->Ccs->DeviceFamily = r->Family;
            p->Ccs->CodegenVersion = r->CgtVersion;
            p->Ccs->OutputFormat = r->Elf ? "ELF" : "COFF";
            p->Ccs->Workspace = r->Workspace;
            p->Ccs->Reading = r;
            // the linker command file: the first .cmd of a configuration (the folder's, relative), as the record says
            for each (CcsConfig^ c in r->Configs)
                if (c->Link->CmdFiles->Count > 0) { p->Ccs->LinkerCommandFile = Relative(dir, c->Link->CmdFiles[0]); break; }

            // the files, grouped by their folder relative to the project; linked ones under "(linked)"
            bool anyCpp = false;
            List<String^>^ all = gcnew List<String^>();
            for each (CcsConfig^ c in r->Configs)
            {
                for each (String^ s in c->Sources) if (!all->Contains(s)) all->Add(s);
                for each (String^ s in c->Link->CmdFiles) if (!all->Contains(s)) all->Add(s);
            }
            for each (String^ h in r->Headers) { String^ abs = r->Dir + "/" + h; if (!all->Contains(abs)) all->Add(abs); }
            for each (String^ n in r->NotBuilt) { String^ abs = r->PlaceOf(n); if (!all->Contains(abs)) all->Add(abs); }
            // a file every configuration excludes is still shown, excluded; one some configuration excludes is excluded there
            for each (CcsConfig^ c in r->Configs)
                for each (String^ e in c->Excluded) { String^ abs = r->Dir + "/" + e; if (File::Exists(abs->Replace(L'/', L'\\')) && !all->Contains(abs)) all->Add(abs); }
            for each (String^ absSlashed in all)
            {
                String^ abs = absSlashed->Replace(L'/', L'\\');
                String^ rel = PathUtil::MakeRelative(dir, abs);
                String^ folder = Path::GetDirectoryName(rel->Replace(L'/', L'\\'));
                if (String::IsNullOrEmpty(folder)) folder = "(project root)";
                if (Path::IsPathRooted(rel)) folder = "(linked)";
                folder = folder->Replace(L'\\', L'/');
                ProjectFolder^ f = p->GetOrAddFolder(folder);
                if (!f->Files->Contains(rel)) f->Files->Add(rel);
                if (PathUtil::HasExtension(abs, ".cpp")) anyCpp = true;
            }
            // What the reading says GRIDE does not build - linear assembly, cl6x's alone - is shown and left out of the
            // build: vectors.asm was handed to asm6x, which stopped at ".macro" (the review of 2026-12-02). The Output line
            // "not built by GRIDE: ..." names them, as before. A library or an object lying in the folder is no longer among
            // them: it is linked, as CCS links it (below, into each configuration's libraries; 2026-12-16).
            for each (String^ n in r->NotBuilt)
            {
                if (CcsReading::Linkable(n)) continue;
                String^ abs = r->PlaceOf(n)->Replace(L'/', L'\\');
                String^ rel = PathUtil::MakeRelative(dir, abs);
                if (!p->ExcludedFiles->Contains(rel)) p->ExcludedFiles->Add(rel);
            }
            // --cpp_default ("Treat C files as C++ files") in a configuration: the project's .c files are C++, all of them
            for each (CcsConfig^ c in r->Configs) if (c->CppDefault) p->CAsCpp = true;
            p->Lang = anyCpp || p->CAsCpp ? Language::Cpp11 : Language::C90;

            // the configurations as GRIDEd builds them: the mapping, into the fields the engine reads
            for each (CcsConfig^ c in r->Configs)
            {
                BuildConfiguration^ b = gcnew BuildConfiguration(c->IsDebug ? "Debug" : "Release", Target::C6747);
                b->Defines->Clear(); b->IncludeDirs->Clear(); b->Libs->Clear(); b->LibDirs->Clear();
                b->OutDir = ".gride/out/" + c->Name;
                b->ObjDir = ".gride/obj/" + c->Name;
                b->Defines->AddRange(c->Defines);
                for each (String^ inc in c->Includes) b->IncludeDirs->Add(Relative(dir, inc));
                // CCS's level and debug model, as the Compiler Options a build reads: they were shown as mapped and
                // every Debug was built -g, every Release -O2 -DNDEBUG (the review of 2026-12-02)
                for each (String^ tool in gcnew array<String^>{ "c", "cxx" })
                {
                    if (c->Opt->Length > 0) p->Options->Set(b->Config, tool + ".opt", c->Opt);
                    if (c->DebugSaid) p->Options->Set(b->Config, tool + ".g", c->Debug ? "1" : "0");
                    // the defines are CCS's alone (b->Defines): GRIDE's own _DEBUG=1 and NDEBUG=1 are no part of the
                    // project, and NDEBUG took a Release's asserts out unasked
                    p->Options->Set(b->Config, tool + ".defines", String::Empty);
                }
                // the undefines and --no_compress go as the compiler's extra flags (the defines carry the define flag)
                List<String^>^ extra = gcnew List<String^>();
                for each (String^ u in c->Undefines) extra->Add("-U" + u);
                // --no_compress is the Compiler Option, which cpp11 and the assembler are given: among the extra flags it
                // went to c90 too, which refuses it - a CCS C project that stored it could not be built
                if (c->NoCompress) p->Options->Set(b->Config, "asm.compress", "0");
                b->ExtraCompileFlags = String::Join(" ", extra);
                for each (String^ s in c->Link->SearchPaths) b->LibDirs->Add(Relative(dir, s));
                // The libraries and objects lying in the project, as CCS hands them to its linker (CcsReading::LinkInputs):
                // before the options' libraries, so before the runtime a CCS project always names (libc.a), and its .a files
                // after them. They were added after, by a test that missed an excluded folder, dropped the second of two
                // files of one name and read a linked resource's name as a path under the project (the review of 2026-12-16).
                List<String^>^ before = gcnew List<String^>();
                List<String^>^ after = gcnew List<String^>();
                r->LinkInputs(c, before, after);
                for each (String^ a in before) b->Libs->Add(PathUtil::MakeRelative(dir, a->Replace(L'/', L'\\')));
                b->Libs->AddRange(c->Link->Libraries);
                for each (String^ a in after) b->Libs->Add(PathUtil::MakeRelative(dir, a->Replace(L'/', L'\\')));
                List<String^>^ link = gcnew List<String^>();
                if (c->Link->Heap->Length > 0) link->Add("--heap_size=" + c->Link->Heap);
                if (c->Link->Stack->Length > 0) link->Add("--stack_size=" + c->Link->Stack);
                for each (String^ d in c->Link->Defines) link->Add("--define=" + d);    // the command files' #ifdef names (OMAPL137.cmd: DSP_CORE)
                if (c->Link->RomModel == 1) link->Add("--rom_model");
                else if (c->Link->RomModel == 0) link->Add("--ram_model");
                b->ExtraLinkFlags = String::Join(" ", link);
                if (c->Link->CmdFiles->Count > 0) b->LinkerCmd = Relative(dir, c->Link->CmdFiles[0]);
                p->Configurations->Add(b);
                List<String^>^ excluded = gcnew List<String^>();
                for each (String^ e in c->Excluded) excluded->Add(e->Replace(L'/', L'\\'));
                // A source another configuration builds and this one does not is excluded here, by the path the project
                // holds it under. The reading has applied CCS's exclusions, which name a linked file by its name in the
                // project - not by where it is: such a file excluded from one configuration was built there all the same
                // (the review of 2026-12-02).
                for each (CcsConfig^ other in r->Configs)
                    for each (String^ s in other->Sources)
                    {
                        if (c->Sources->Contains(s)) continue;
                        String^ rel = PathUtil::MakeRelative(dir, s->Replace(L'/', L'\\'));
                        if (!excluded->Contains(rel)) excluded->Add(rel);
                    }
                p->ExcludedByConfig[b->Config] = excluded;
            }
            if (p->Configurations->Count == 0)
            {
                p->Configurations->Add(gcnew BuildConfiguration("Debug", Target::C6747));
                p->Configurations->Add(gcnew BuildConfiguration("Release", Target::C6747));
                for each (BuildConfiguration^ c in p->Configurations)
                {
                    c->OutDir = ".gride/out/" + c->Config;
                    c->ObjDir = ".gride/obj/" + c->Config;
                }
            }
            if (!String::IsNullOrEmpty(p->Ccs->LinkerCommandFile))
                for each (BuildConfiguration^ c in p->Configurations)
                    if (String::IsNullOrEmpty(c->LinkerCmd)) c->LinkerCmd = p->Ccs->LinkerCommandFile;

            // the lines the Output pane shows (the Messages lines and the sources line)
            for each (CcsConfig^ c in r->Configs) p->Ccs->ReportLines->Add(r->Report(c->IsDebug));
            String^ sources = r->SourceReport();
            if (sources->Length > 0) p->Ccs->ReportLines->Add(sources);
            for each (String^ refusal in r->Refusals) p->Ccs->ReportLines->Add("CCS project " + r->Name + ": GRIDE would refuse it - " + refusal + "; read all the same, the build stands on what was read");
            p->IsDirty = false;
            return p;
        }

    private:
        // a path inside the project folder is kept relative; one outside stays absolute
        static String^ Relative(String^ dir, String^ absSlashed)
        {
            String^ abs = absSlashed->Replace(L'/', L'\\');
            try
            {
                if (Path::IsPathRooted(abs))
                {
                    String^ rel = PathUtil::MakeRelative(dir, abs);
                    if (!rel->StartsWith("..") && !Path::IsPathRooted(rel)) return rel;
                }
            }
            catch (Exception^) { }
            return abs;
        }
    };
}}
