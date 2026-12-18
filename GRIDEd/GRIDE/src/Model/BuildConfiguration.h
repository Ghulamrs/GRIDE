// =============================================================================
//  BuildConfiguration.h - settings of one "Config|Target" pair of a project,
//  e.g. "Debug|TMS320C6747". Stored inside the .pro under "configurations".
// =============================================================================
#pragma once
#include "../Core/Json.h"
#include "../Core/LanguageTarget.h"

namespace Gride { namespace Model {

    using namespace Gride::Core;

    public ref class BuildConfiguration
    {
    public:
        BuildConfiguration(String^ config, Target target)
        {
            Config = config;
            TargetKind = target;
            Defines = gcnew List<String^>();
            IncludeDirs = gcnew List<String^>();
            LibDirs = gcnew List<String^>();
            Libs = gcnew List<String^>();
            ApplyDefaults();
        }

        property String^ Config;              // "Debug" / "Release"
        property Target  TargetKind;
        property String^ OutDir;              // relative to project, e.g. out/Debug/C6747
        property String^ ObjDir;              // relative to project, e.g. obj/Debug/C6747
        property List<String^>^ Defines;
        property List<String^>^ IncludeDirs;  // relative or absolute
        property List<String^>^ LibDirs;
        property List<String^>^ Libs;
        // No "Optimisation" (2026-12-16, the audit's I3): it was saved as "optimise" and no build read it. The
        // Compiler Options' Optimisation is the one control; an "optimise" still in a .pro is said by the block.
        property String^ LinkerCmd;           // linker command file (DSP)
        property String^ ExtraCompileFlags;
        property String^ ExtraLinkFlags;
        // "asmFlags", which the block gives the assembler as $(AsmFlags) (compile 1.15). The grid has no row for it: it is
        // kept as the .pro has it, so that a save by Black does not take it out of the entry
        property String^ AsmFlags;
        property String^ OutputName;          // program name without extension (default = project name)

        property String^ Key { String^ get() { return ConfigName::Make(Config, TargetKind); } }
        property bool IsDebug { bool get() { return String::Compare(Config, "Debug", true) == 0; } }

        void ApplyDefaults()
        {
            String^ folder = TargetInfo::FolderName(TargetKind);
            OutDir = "out/" + Config + "/" + folder;
            ObjDir = "obj/" + Config + "/" + folder;
            // Nothing is invented for a project (2026-11-13, the census's finding C4): until then every configuration
            // began with the define DEBUG or NDEBUG and the include folder "inc", whether or not the project had
            // one, so that one define reached a compiler twice (-D_DEBUG=1 from the Compiler Options, -DDEBUG from
            // here). A define is the Compiler Options'; an include folder is what the project names. A .pro that
            // stores the old defaults keeps them.
            Defines->Clear();
            IncludeDirs->Clear();
            LibDirs->Clear();
            Libs->Clear();
            // The C6747 gets no linker command file and no library of its own (2026-12-16, the audit's I2): it had
            // "c6747.cmd" whether or not the project had such a file - without one every build warned and linked GRIDE's
            // ti-link.cmd - and "rts6x.lib", which toolchain.json links already. A .cmd among the project's files is the
            // one linked, by the block and by Black's own planner (BuildEngine::LinkerCmdOf).
            LinkerCmd = String::Empty;
            ExtraCompileFlags = String::Empty;
            ExtraLinkFlags = String::Empty;
            AsmFlags = String::Empty;
            OutputName = String::Empty;
        }

        BuildConfiguration^ Clone()
        {
            BuildConfiguration^ c = gcnew BuildConfiguration(Config, TargetKind);
            c->OutDir = OutDir; c->ObjDir = ObjDir;
            c->Defines = gcnew List<String^>(Defines);
            c->IncludeDirs = gcnew List<String^>(IncludeDirs);
            c->LibDirs = gcnew List<String^>(LibDirs);
            c->Libs = gcnew List<String^>(Libs);
            c->LinkerCmd = LinkerCmd;
            c->ExtraCompileFlags = ExtraCompileFlags; c->ExtraLinkFlags = ExtraLinkFlags;
            c->AsmFlags = AsmFlags;
            c->OutputName = OutputName;
            return c;
        }

        JsonValue^ ToJson()
        {
            JsonValue^ o = JsonValue::MakeObject();
            o->SetString("outDir", OutDir);
            o->SetString("objDir", ObjDir);
            o->SetList("defines", Defines);
            o->SetList("includeDirs", IncludeDirs);
            o->SetList("libDirs", LibDirs);
            o->SetList("libs", Libs);
            if (!String::IsNullOrEmpty(LinkerCmd)) o->SetString("linkerCmd", LinkerCmd);
            if (!String::IsNullOrEmpty(ExtraCompileFlags)) o->SetString("compileFlags", ExtraCompileFlags);
            if (!String::IsNullOrEmpty(AsmFlags)) o->SetString("asmFlags", AsmFlags);
            if (!String::IsNullOrEmpty(ExtraLinkFlags)) o->SetString("linkFlags", ExtraLinkFlags);
            if (!String::IsNullOrEmpty(OutputName)) o->SetString("outputName", OutputName);
            return o;
        }

        static BuildConfiguration^ FromJson(String^ key, JsonValue^ o)
        {
            BuildConfiguration^ c = gcnew BuildConfiguration(ConfigName::ConfigPart(key),
                                                             TargetInfo::Parse(ConfigName::TargetPart(key)));
            if (o == nullptr || !o->IsObject) return c;
            c->OutDir = o->GetString("outDir", c->OutDir);
            c->ObjDir = o->GetString("objDir", c->ObjDir);
            if (o->Has("defines"))     c->Defines = o->GetStringList("defines");
            if (o->Has("includeDirs")) c->IncludeDirs = o->GetStringList("includeDirs");
            if (o->Has("libDirs"))     c->LibDirs = o->GetStringList("libDirs");
            if (o->Has("libs"))        c->Libs = o->GetStringList("libs");
            c->LinkerCmd = o->GetString("linkerCmd", c->LinkerCmd);
            c->ExtraCompileFlags = o->GetString("compileFlags", String::Empty);
            c->AsmFlags = o->GetString("asmFlags", String::Empty);
            c->ExtraLinkFlags = o->GetString("linkFlags", String::Empty);
            c->OutputName = o->GetString("outputName", String::Empty);
            return c;
        }

        // Whether an entry holds only what the Properties dialog of Setup 1.10.36 and before wrote unasked, for the
        // configuration it showed (2026-12-16, the audit's I1): the rule's folders, no define, no folder, no library,
        // an "optimise", and on the C6747 "rts6x.lib" and - where the project's folder has no such file - "c6747.cmd".
        // Such an entry is no choice of the project's - and it hid Grey's configuration from the build - so it is
        // dropped when the project is read, and the next save takes it out of the file. The block reads it the same
        // way (compile 1.15), but for "optimise": any word of it is nothing here, since Black holds none - the block
        // still reads an entry whose word is not the kind's own, to say that it is not read.
        // `projectDir`: where a "c6747.cmd" of the project's own would lie; Black's template writes one, and then the
        // entry names the project's file and is kept.
        static bool IsUnasked(String^ key, JsonValue^ o, String^ projectDir)
        {
            if (o == nullptr || !o->IsObject) return false;
            String^ config = ConfigName::ConfigPart(key);
            Target t = TargetInfo::Parse(ConfigName::TargetPart(key));
            bool c6747 = t == Target::C6747;
            String^ folder = TargetInfo::FolderName(t);
            for each (String^ k in o->KeyNames)
                if (k != "outDir" && k != "objDir" && k != "defines" && k != "includeDirs" && k != "libDirs" && k != "libs" &&
                    k != "optimise" && k != "linkerCmd") return false;
            if (o->Has("outDir") && !SameFolder(o->GetString("outDir", String::Empty), "out/" + config + "/" + folder)) return false;
            if (o->Has("objDir") && !SameFolder(o->GetString("objDir", String::Empty), "obj/" + config + "/" + folder)) return false;
            for each (String^ k in gcnew array<String^>{ "defines", "includeDirs", "libDirs" })
                if (o->Has(k) && Said(o->GetStringList(k))->Count > 0) return false;
            List<String^>^ libs = o->Has("libs") ? Said(o->GetStringList("libs")) : gcnew List<String^>();
            if (libs->Count > 0 && !(c6747 && libs->Count == 1 && String::Compare(libs[0]->Trim(), "rts6x.lib", true) == 0)) return false;
            String^ cmd = o->GetString("linkerCmd", String::Empty)->Trim();
            if (cmd->Length == 0) return true;
            if (!c6747 || String::Compare(cmd, "c6747.cmd", true) != 0) return false;
            try { return String::IsNullOrEmpty(projectDir) || !System::IO::File::Exists(System::IO::Path::Combine(projectDir, cmd)); }
            catch (Exception^) { return true; }
        }

        // Whether this holds nothing but the defaults of its Config|Target as Black gives them now: what the Properties
        // dialog shows for a configuration the project does not store, and does not keep unless it was edited
        property bool IsDefault
        {
            bool get() { return JsonWriter::Write(ToJson()) == JsonWriter::Write((gcnew BuildConfiguration(Config, TargetKind))->ToJson()); }
        }

    private:
        // a list's entries that say something: a blank one is none, as the block reads it
        static List<String^>^ Said(List<String^>^ all)
        {
            List<String^>^ r = gcnew List<String^>();
            if (all != nullptr) for each (String^ s in all) if (!String::IsNullOrWhiteSpace(s)) r->Add(s);
            return r;
        }
        static bool SameFolder(String^ a, String^ b)
        {
            return String::Compare(a->Trim()->Replace(L'\\', L'/')->TrimEnd(L'/'), b, true) == 0;
        }
    };
}}
