// Black's own planner: where the C6747's runtime directory (toolchain.json's lib\tms6747) is taken from. 1.10.45
// gave it back as "lib\tms6747" - relative - whenever the current directory held such a folder: GRIDE started from
// the Start menu, whose shortcut starts it in its own folder. lnk6x runs in the project's folder, so its
// -i "lib\tms6747" found nothing there and the link said "rts6x.lib: cannot open" (a CCS 7.4 project, which Black
// always plans itself, and any project once Tools > Options > Toolchains is changed); the user had to give the
// project GRIDE's lib folder in full. The directory is GRIDE's own: whatever the current directory, it is the
// absolute lib\tms6747 beside GRIDE.exe. run.cmd builds this against Black's headers into %TEMP%, with a
// lib\tms6747\rts6x.lib beside it as an installation has it, and runs it.
#include "Settings/ToolchainSettings.h"
using namespace System;
using namespace System::IO;
using namespace Gride::Core;
using namespace Gride::Settings;
static int checks = 0, failed = 0;
static void check(bool ok, String^ what) { ++checks; if (!ok) ++failed; Console::WriteLine((ok ? "ok    " : "FAIL  ") + what); }

int main()
{
    String^ beside = AppDomain::CurrentDomain->BaseDirectory->TrimEnd(L'\\');
    String^ runtime = Path::Combine(Path::Combine(beside, "lib"), "tms6747");
    if (!File::Exists(Path::Combine(runtime, "rts6x.lib"))) { Console::WriteLine("no lib\\tms6747\\rts6x.lib beside the program - run.cmd puts one there"); return 2; }
    String^ project = Path::Combine(beside, "project");
    Directory::CreateDirectory(project);
    // the folder GRIDE.exe is in (the Start menu's), a project's folder (an Explorer double-click's), each twice
    for each (String^ cwd in gcnew array<String^>{ beside, project, beside, project })
    {
        Directory::SetCurrentDirectory(cwd);
        ToolchainSettings^ tc = gcnew ToolchainSettings(Target::C6747);
        String^ dir = tc->ResolveRuntimeDir();
        String^ where = cwd == beside ? "GRIDE's own folder" : "a project's folder";
        check(!String::IsNullOrEmpty(dir) && Path::IsPathRooted(dir), "the current directory " + where + ": the runtime directory is absolute: \"" + dir + "\"");
        check(!String::IsNullOrEmpty(dir) && Path::IsPathRooted(dir) &&
              String::Equals(Path::GetFullPath(dir)->TrimEnd(L'\\'), runtime, StringComparison::OrdinalIgnoreCase),
              "the current directory " + where + ": it is lib\\tms6747 beside GRIDE.exe (" + runtime + ")");
    }
    Console::WriteLine(String::Format("{0} checks, {1} failed", checks, failed));
    return failed == 0 ? 0 : 1;
}
