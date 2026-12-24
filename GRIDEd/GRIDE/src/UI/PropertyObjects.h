// =============================================================================
//  PropertyObjects.h - small "view" classes shown in the Properties pane and
//  in Project > Properties. Attributes give the PropertyGrid its categories,
//  descriptions and read-only flags.
// =============================================================================
#pragma once
#include "../Model/Workspace.h"
#include "../Settings/GrideSettings.h"

#define GR_CAT(c)  [System::ComponentModel::Category(c)]
#define GR_DESC(d) [System::ComponentModel::Description(d)]
#define GR_RO      [System::ComponentModel::ReadOnly(true)]
#define GR_NAME(n) [System::ComponentModel::DisplayName(n)]

namespace Gride { namespace UI {

    using namespace Gride::Core;
    using namespace Gride::Model;
    using namespace Gride::Settings;

    // ---- a file selected in Project Explorer or open in the editor ------------
    public ref class FileProperties
    {
    public:
        FileProperties(String^ path, GrideProject^ project, GrideSettings^ s)
        {
            this->path = path; this->project = project;
            Gride::Core::Language pl = Gride::Core::Language::C90;
            if (project != nullptr) pl = project->Lang;
            lang = s->DetectLanguage(path, pl, project != nullptr && project->CAsCpp);
        }

        GR_CAT("File") GR_RO GR_DESC("File name.")
        property String^ Name { String^ get() { return Path::GetFileName(path); } }

        GR_CAT("File") GR_RO GR_NAME("Full Path")
        property String^ FullPath { String^ get() { return path; } }

        GR_CAT("File") GR_RO GR_NAME("Relative Path") GR_DESC("Path as stored in the .pro file.")
        property String^ RelativePath { String^ get() { return project != nullptr ? project->ToRelative(path) : path; } }

        GR_CAT("File") GR_RO
        property String^ Language { String^ get() { return LanguageInfo::Name(lang); } }

        GR_CAT("File") GR_RO GR_NAME("Size (bytes)")
        property long long Size { long long get() { if (!File::Exists(path)) return 0; return (gcnew FileInfo(path))->Length; } }

        GR_CAT("File") GR_RO
        property DateTime Modified { DateTime get() { return File::Exists(path) ? File::GetLastWriteTime(path) : DateTime::MinValue; } }

        GR_CAT("Build") GR_RO
        property String^ Project { String^ get() { if (project == nullptr) return "(none)"; return project->Name; } }

        GR_CAT("Build") GR_NAME("Excluded From Build") GR_DESC("Skip this file when building the project.")
        property bool Excluded
        {
            bool get() { return project != nullptr && project->IsExcluded(path); }
            // a CCS project's exclusions are per configuration: Project > Exclude From Build changes them
            void set(bool v) { if (project != nullptr && !project->IsReadOnly) { project->SetExcluded(path, v); project->Save(); } }
        }

    private:
        String^ path;
        GrideProject^ project;
        Gride::Core::Language lang;
    };

    // ---- a project node -----------------------------------------------------
    public ref class ProjectProperties
    {
    public:
        ProjectProperties(GrideProject^ p) { project = p; }

        GR_CAT("Project") GR_RO
        property String^ Name { String^ get() { return project->Name; } }

        GR_CAT("Project") GR_RO
        property String^ Language { String^ get() { return LanguageInfo::Name(project->Lang); } }

        GR_CAT("Project") GR_RO
        property String^ Template { String^ get() { return project->Template; } }

        GR_CAT("Project") GR_RO GR_NAME("Project File")
        property String^ FilePath { String^ get() { return project->FilePath; } }

        GR_CAT("Project") GR_RO GR_NAME("Project kind") GR_DESC("A program links and runs; a library is archived into <name>.lib for the projects that reference it.")
        property String^ Kind { String^ get() { return ProjectGraph::IsLibrary(project, nullptr) ? "Library" : "Program"; } }

        GR_CAT("Project") GR_RO GR_NAME("Exported include folders") GR_DESC("A library's: the folders the projects that reference it compile with.")
        property String^ Exports { String^ get() { return project->IsLibrary ? String::Join(";", project->ExportIncludes) : String::Empty; } }

        GR_CAT("Project") GR_RO
        property String^ Targets
        {
            String^ get()
            {
                List<String^>^ t = gcnew List<String^>();
                for each (Target x in project->Targets) t->Add(TargetInfo::Name(x));
                return String::Join(", ", t);
            }
        }

        GR_CAT("Project") GR_RO GR_NAME("Files never written (CCS / Visual Studio)")
        GR_DESC("GRIDE never writes CCS's or Visual Studio's files. A CCS project's include folders, defines, libraries, Compiler Options and files are changed in GRIDE all the same, and kept beside the project (.gride\\edits.json).")
        property bool ReadOnlyCcs { bool get() { return project->IsReadOnly; } }

        GR_CAT("Code Composer Studio") GR_RO GR_NAME("Changed in GRIDE")
        GR_DESC("What GRIDE lays over the CCS files, kept beside the project (.gride\\edits.json); Project > Properties takes a value back to CCS's.")
        property String^ CcsChanges
        {
            String^ get() { List<String^>^ l = CcsEdits::Lines(project); return project->TakesCcsEdits ? (l->Count == 0 ? "nothing - as the CCS files say" : String::Join("; ", l)) : String::Empty; }
        }

        GR_CAT("Code Composer Studio") GR_RO GR_NAME("Library")
        GR_DESC("A configuration whose artifactExtension is lib (or a staticLib artefact): GRIDE archives its objects with ar6x - no link, nothing to run.")
        property String^ CcsLibrary
        {
            String^ get()
            {
                String^ d = project->CcsLibraryName("Debug"), ^ r = project->CcsLibraryName("Release");
                if (d == nullptr && r == nullptr) return project->IsCcs ? "no - a program" : String::Empty;
                return "Debug: " + (d == nullptr ? "a program" : d) + ", Release: " + (r == nullptr ? "a program" : r);
            }
        }

        GR_CAT("Visual Studio") GR_RO GR_NAME("Version")
        property String^ VsVersion { String^ get() { return project->Vs != nullptr ? project->Vs->Version : String::Empty; } }

        GR_CAT("Visual Studio") GR_RO GR_NAME("Solution")
        property String^ VsSolution { String^ get() { return project->Vs != nullptr ? project->Vs->SolutionPath : String::Empty; } }

        GR_CAT("Visual Studio") GR_RO GR_NAME("Configurations")
        property String^ VsConfigurations { String^ get() { return project->Vs != nullptr ? String::Join(", ", project->Vs->Configurations) : String::Empty; } }

        GR_CAT("Project") GR_RO GR_NAME("Files")
        property int FileCount { int get() { return project->AllFiles()->Count; } }

        GR_CAT("Code Composer Studio") GR_RO GR_NAME("Device")
        property String^ Device { String^ get() { return project->Ccs != nullptr ? project->Ccs->DeviceVariant : String::Empty; } }

        GR_CAT("Code Composer Studio") GR_RO GR_NAME("Code Gen Tools")
        property String^ CodegenVersion { String^ get() { return project->Ccs != nullptr ? project->Ccs->CodegenVersion : String::Empty; } }

        GR_CAT("Code Composer Studio") GR_RO GR_NAME("Output Format")
        property String^ OutputFormat { String^ get() { return project->Ccs != nullptr ? project->Ccs->OutputFormat : String::Empty; } }

    private:
        GrideProject^ project;
    };

    // ---- a project's kind and a library's exports, as Project > Properties edits them (Setup 1.10.47) ------------
    public enum class ProjectKindChoice { Program, Library };

    public ref class ProjectKindEdit
    {
    public:
        ProjectKindEdit(GrideProject^ p)
        {
            Kind = p->IsLibrary ? ProjectKindChoice::Library : ProjectKindChoice::Program;
            WasKind = Kind;
            Exports = String::Join(";", p->ExportIncludes);
            WasExports = Exports;
        }
        property ProjectKindChoice Kind;
        property ProjectKindChoice WasKind;
        property String^ Exports;
        property String^ WasExports;

        // into the project where changed: "kind" written; "exports" written, or taken out when emptied (then the library
        // gives the folders of the headers it lists)
        void Apply(GrideProject^ p)
        {
            if (Kind != WasKind) p->ProjectKind = Kind == ProjectKindChoice::Library ? "library" : "program";
            if (Kind == ProjectKindChoice::Library && !String::Equals(Exports, WasExports))
            {
                p->ExportIncludes->Clear();
                for each (String^ s in (Exports == nullptr ? String::Empty : Exports)->Split(L';'))
                    if (s->Trim()->Length > 0) p->ExportIncludes->Add(s->Trim()->Replace(L'\\', L'/'));
                p->ExportsSaid = p->ExportIncludes->Count > 0;
            }
        }
    };

    // ---- editable view of one BuildConfiguration (Project > Properties) ----------
    public ref class ConfigurationView
    {
    public:
        ConfigurationView(BuildConfiguration^ c) { cfg = c; }

        GR_CAT("General") GR_RO
        property String^ Configuration { String^ get() { return cfg->Key; } }

        GR_CAT("General") GR_NAME("Output Directory") GR_DESC("Relative to the project folder.")
        property String^ OutDir { String^ get() { return cfg->OutDir; } void set(String^ v) { cfg->OutDir = v; } }

        GR_CAT("General") GR_NAME("Intermediate Directory") GR_DESC("Where .asm and object files go.")
        property String^ ObjDir { String^ get() { return cfg->ObjDir; } void set(String^ v) { cfg->ObjDir = v; } }

        GR_CAT("General") GR_NAME("Output Name") GR_DESC("Program name without extension. Empty = project name.")
        property String^ OutputName { String^ get() { return cfg->OutputName; } void set(String^ v) { cfg->OutputName = v; } }

        GR_CAT("Compiler") GR_NAME("Preprocessor Definitions") GR_DESC("Separate with ';'.")
        property String^ Defines { String^ get() { return Join(cfg->Defines); } void set(String^ v) { cfg->Defines = Split(v); } }

        GR_CAT("Compiler") GR_NAME("Include Directories") GR_DESC("Separate with ';'. Relative to the project folder.")
        property String^ IncludeDirs { String^ get() { return Join(cfg->IncludeDirs); } void set(String^ v) { cfg->IncludeDirs = Split(v); } }

        // no Optimisation here (2026-12-16, the audit's I3): it was saved and no build read it - the Compiler Options'
        // Optimisation is the one control

        GR_CAT("Compiler") GR_NAME("Additional Options")
        property String^ CompileFlags { String^ get() { return cfg->ExtraCompileFlags; } void set(String^ v) { cfg->ExtraCompileFlags = v; } }

        GR_CAT("Linker") GR_NAME("Linker Command File") GR_DESC("Memory map for the DSP target. Empty: a .cmd among the project's files, else GRIDE's own one flat memory.")
        property String^ LinkerCmd { String^ get() { return cfg->LinkerCmd; } void set(String^ v) { cfg->LinkerCmd = v; } }

        GR_CAT("Linker") GR_NAME("Libraries") GR_DESC("This configuration's own, separated by ';' - beside the project's Libraries to link, which every configuration links.")
        property String^ Libs { String^ get() { return Join(cfg->Libs); } void set(String^ v) { cfg->Libs = Split(v); } }

        GR_CAT("Linker") GR_NAME("Library Directories") GR_DESC("Separate with ';'.")
        property String^ LibDirs { String^ get() { return Join(cfg->LibDirs); } void set(String^ v) { cfg->LibDirs = Split(v); } }

        GR_CAT("Linker") GR_NAME("Additional Options")
        property String^ LinkFlags { String^ get() { return cfg->ExtraLinkFlags; } void set(String^ v) { cfg->ExtraLinkFlags = v; } }

    protected:
        static List<String^>^ SplitList(String^ v) { return Split(v); }

    private:
        BuildConfiguration^ cfg;
        static String^ Join(List<String^>^ l) { return String::Join(";", l); }
        static List<String^>^ Split(String^ v)
        {
            List<String^>^ r = gcnew List<String^>();
            if (v == nullptr) return r;
            for each (String^ s in v->Split(L';'))
                if (s->Trim()->Length > 0) r->Add(s->Trim());
            return r;
        }
    };

    // ---- a .pro's configuration with the project's kind (Project > Properties, 1.10.47) ------------------------------
    public ref class KindConfigurationView : public ConfigurationView
    {
    public:
        KindConfigurationView(BuildConfiguration^ c, ProjectKindEdit^ k) : ConfigurationView(c) { kind = k; }

        GR_CAT("Project") GR_NAME("Project kind") GR_DESC("Program: linked into a program that runs. Library: archived into <name>.lib, which the projects that reference it link.")
        property ProjectKindChoice Kind { ProjectKindChoice get() { return kind->Kind; } void set(ProjectKindChoice v) { kind->Kind = v; } }

    protected:
        ProjectKindEdit^ kind;
    };

    public ref class LibraryConfigurationView : public KindConfigurationView
    {
    public:
        LibraryConfigurationView(BuildConfiguration^ c, ProjectKindEdit^ k) : KindConfigurationView(c, k) {}

        GR_CAT("Project") GR_NAME("Exported include folders")
        GR_DESC("Separate with ';'. Relative to the project folder. The projects that reference this library compile with them. Empty: the folders of the headers the library lists.")
        property String^ Exports { String^ get() { return kind->Exports; } void set(String^ v) { kind->Exports = v; } }
    };

    // ---- a CCS project's configuration (Project > Properties, 2026-12-17) ----------
    // The include folders and defines as the CCS project says them, changed here: a change is kept beside the project (.gride\edits.json)
    // (CcsEdits.h), never in CCS's files, and shown bold; right-click > Reset takes CCS's value again. The libraries are
    // changed in the dialog's Libraries to link; the rest is shown as read.
    public ref class CcsConfigurationView
    {
    public:
        CcsConfigurationView(GrideProject^ p, BuildConfiguration^ c, BuildConfiguration^ fromCcs) { project = p; cfg = c; ccs = fromCcs; }

        GR_CAT("General") GR_RO
        property String^ Configuration { String^ get() { return cfg->Key; } }

        GR_CAT("General") GR_RO GR_NAME("Output Directory") GR_DESC("Where GRIDE builds a CCS project: under .gride, beside CCS's own.")
        property String^ OutDir { String^ get() { return cfg->OutDir; } }

        GR_CAT("Compiler") GR_NAME("Preprocessor Definitions")
        GR_DESC("Separate with ';'. From the CCS project; a change is kept beside the project (.gride\\edits.json) and shown bold - right-click > Reset takes CCS's again.")
        property String^ Defines { String^ get() { return Join(cfg->Defines); } void set(String^ v) { cfg->Defines = Split(v); } }
        bool ShouldSerializeDefines() { return CcsEdits::Difference(project, ccs->Defines, cfg->Defines, false) != nullptr; }
        void ResetDefines() { cfg->Defines = gcnew List<String^>(ccs->Defines); }

        GR_CAT("Compiler") GR_NAME("Include Directories")
        GR_DESC("Separate with ';'; relative to the project folder. From the CCS project; a change is kept beside the project (.gride\\edits.json) and shown bold - right-click > Reset takes CCS's again.")
        property String^ IncludeDirs { String^ get() { return Join(cfg->IncludeDirs); } void set(String^ v) { cfg->IncludeDirs = Split(v); } }
        bool ShouldSerializeIncludeDirs() { return CcsEdits::Difference(project, ccs->IncludeDirs, cfg->IncludeDirs, true) != nullptr; }
        void ResetIncludeDirs() { cfg->IncludeDirs = gcnew List<String^>(ccs->IncludeDirs); }

        GR_CAT("Compiler") GR_RO GR_NAME("Additional Options") GR_DESC("The undefines, as read from the CCS project.")
        property String^ CompileFlags { String^ get() { return cfg->ExtraCompileFlags; } }

        GR_CAT("Linker") GR_RO GR_NAME("Linker Command File")
        property String^ LinkerCmd { String^ get() { return cfg->LinkerCmd; } }

        GR_CAT("Linker") GR_RO GR_NAME("Library Search Paths")
        property String^ LibDirs { String^ get() { return Join(cfg->LibDirs); } }

        GR_CAT("Linker") GR_RO GR_NAME("Additional Options")
        property String^ LinkFlags { String^ get() { return cfg->ExtraLinkFlags; } }

        // this configuration's include folders, defines and libraries as the CCS project says them
        void BackToCcs()
        {
            cfg->Defines = gcnew List<String^>(ccs->Defines);
            cfg->IncludeDirs = gcnew List<String^>(ccs->IncludeDirs);
            cfg->Libs = gcnew List<String^>(ccs->Libs);
        }

    private:
        GrideProject^ project;
        BuildConfiguration^ cfg;
        BuildConfiguration^ ccs;
        static String^ Join(List<String^>^ l) { return String::Join(";", l); }
        static List<String^>^ Split(String^ v)
        {
            List<String^>^ r = gcnew List<String^>();
            if (v == nullptr) return r;
            for each (String^ s in v->Split(L';'))
                if (s->Trim()->Length > 0) r->Add(s->Trim());
            return r;
        }
    };

    // ---- workspace node -------------------------------------------------------
    public ref class WorkspaceProperties
    {
    public:
        WorkspaceProperties(Workspace^ w) { ws = w; }
        GR_CAT("Workspace") GR_RO property String^ Name { String^ get() { return ws->Name; } }
        GR_CAT("Workspace") GR_RO GR_NAME("Workspace File") property String^ FilePath { String^ get() { return ws->FilePath; } }
        GR_CAT("Workspace") GR_RO property int Projects { int get() { return ws->Projects->Count; } }
        GR_CAT("Workspace") GR_RO GR_NAME("Active Project") property String^ Startup { String^ get() { return ws->StartupName; } }
        GR_CAT("Build") GR_RO GR_NAME("Active Configuration") property String^ Config { String^ get() { return ws->ActiveConfig; } }
        GR_CAT("Build") GR_RO GR_NAME("Active Target") property String^ TargetName { String^ get() { return TargetInfo::Name(ws->ActiveTarget); } }
    private:
        Workspace^ ws;
    };
}}

#undef GR_CAT
#undef GR_DESC
#undef GR_RO
#undef GR_NAME
