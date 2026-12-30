// messages - Black's own reader of tool output (src/Services/BuildMessage.h) over a file of real messages, so that a
// change to its rules shows which rows of the Error List it moves. run.cmd builds it and compares with expected.txt.
//   @tool <name> | <workDir> | <source>     begins a tool's run; every other line is one line of its output
#using <System.dll>
#using <System.Core.dll>          // HashSet, which BuildMessage.h holds since compile 1.24
#using <System.Windows.Forms.dll>
#using <System.Drawing.dll>
#include "Services/BuildMessage.h"
using namespace Gride::Services;
int main(array<String^>^ args)
{
    DiagnosticReader^ r = nullptr;
    for each (String^ line in File::ReadAllLines(args[0]))
    {
        if (line->StartsWith("@tool "))
        {
            array<String^>^ p = line->Substring(6)->Split(L'|');
            String^ src = p->Length > 2 ? p[2]->Trim() : nullptr;
            r = gcnew DiagnosticReader(p[1]->Trim(), nullptr, String::IsNullOrEmpty(src) ? nullptr : src, p[0]->Trim());
            Console::WriteLine("== " + p[0]->Trim());
            continue;
        }
        BuildMessage^ m = r->Feed(line);
        if (m == nullptr) continue;
        String^ text = m->Text->Length > 60 ? m->Text->Substring(0, 60) : m->Text;
        Severity s = m->Sev;
        Console::WriteLine("{0,-7} {1}({2},{3}) | {4}", s, m->File->Length == 0 ? "-" : m->File, m->Line, m->Column, text);
    }
    return 0;
}
