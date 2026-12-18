// debug-format - the Debug panes' text work (src\Services\DebugFormat.h, and Grey's copy, GRIDE 2.0\src\Debug\
// DebugFormat.h) on fixed cases: the Memory pane's address - 64-bit, with or without ' and ` - and the address in a
// debugger's value (D9, I7); the Registers pane's values, grouped, and rflags decoded (D18); the line mark of a
// generated .s where a source line's code begins (D18, I13), on c90's .s for Windows and for the C6747 (case\) and
// gas's .loc. run.cmd builds it and runs it; it says each case that is wrong, and exits 1 if one is.
#using <System.dll>
#include "Services/DebugFormat.h"
#include "../../../../GRIDE 2.0/src/Debug/DebugFormat.h"
using namespace System;
using namespace System::IO;

static int wrong = 0, ran = 0;

static void Expect(String^ who, String^ what, String^ got, String^ want)
{
    ran++;
    if (String::Equals(got, want)) return;
    wrong++;
    Console::WriteLine("{0}: {1} gave [{2}], not [{3}]", who, what, got, want);
}

static String^ Hex(bool ok, UInt64 v) { return ok ? "0x" + v.ToString("x") : "no"; }

// the .s line a source line is found at, as "<index>: <the line>"
static String^ At(array<String^>^ lines, int i) { return i < 0 ? "-1" : i + ": " + lines[i]->Trim(); }

template <class DA, class RT, class AL>
static void Cases(String^ who, String^ dir)
{
    UInt64 v;
    // the Memory pane's address box
    Expect(who, "Parse 0x000000a6'b2fffb48", Hex(DA::Parse("0x000000a6'b2fffb48", v), v), "0xa6b2fffb48");
    Expect(who, "Parse 000000a6`b2fffb48", Hex(DA::Parse("000000a6`b2fffb48", v), v), "0xa6b2fffb48");
    Expect(who, "Parse 0x00007ff6'12340000 with spaces", Hex(DA::Parse("  0x00007ff6'12340000 ", v), v), "0x7ff612340000");
    Expect(who, "Parse 0x11800000", Hex(DA::Parse("0x11800000", v), v), "0x11800000");
    Expect(who, "Parse 11800000", Hex(DA::Parse("11800000", v), v), "0x11800000");
    Expect(who, "Parse 0X1180'0000", Hex(DA::Parse("0X1180'0000", v), v), "0x11800000");
    Expect(who, "Parse 0xffffffffffffffff", Hex(DA::Parse("0xffffffffffffffff", v), v), "0xffffffffffffffff");
    Expect(who, "Parse face (a name)", Hex(DA::Parse("face", v), v), "no");
    Expect(who, "Parse &alice", Hex(DA::Parse("&alice", v), v), "no");
    Expect(who, "Parse 0x", Hex(DA::Parse("0x", v), v), "no");
    Expect(who, "Parse 0x1'", Hex(DA::Parse("0x1'", v), v), "no");
    Expect(who, "Parse 0x1''2", Hex(DA::Parse("0x1''2", v), v), "no");
    Expect(who, "Parse 17 digits", Hex(DA::Parse("0x10000000000000000", v), v), "no");
    Expect(who, "Parse 0x12g4", Hex(DA::Parse("0x12g4", v), v), "no");
    // the address a value begins with
    Expect(who, "InValue cdb pointer", Hex(DA::InValue("0x000000a6`b2fffb48", v), v), "0xa6b2fffb48");
    Expect(who, "InValue cdb typed", Hex(DA::InValue("struct account * 0x000000a6`b2fffb48", v), v), "0xa6b2fffb48");
    Expect(who, "InValue gdb", Hex(DA::InValue("(int *) 0x80001234 <x>", v), v), "0x80001234");
    Expect(who, "InValue aggregate", Hex(DA::InValue("{owner = \"alice\", next = 0x0}", v), v), "no");
    Expect(who, "InValue text", Hex(DA::InValue("\"0x12\"", v), v), "no");
    Expect(who, "InValue int", Hex(DA::InValue("5", v), v), "no");
    // digits in fours
    Expect(who, "Grouped", DA::Grouped("000000a6b2fffb48"), "0000'00a6'b2ff'fb48");
    Expect(who, "RowAddress narrow", DA::RowAddress(0x11800000ull, false), "11800000");
    Expect(who, "RowAddress wide", DA::RowAddress(0xa6b2fffb48ull, true), "0000'00A6'B2FF'FB48");
    Expect(who, "Typed wide", DA::Typed(0xa6b2fffb48ull), "0x0000'00a6'b2ff'fb48");
    Expect(who, "Typed narrow", DA::Typed(0x11800000ull), "0x1180'0000");
    // the Registers pane
    Expect(who, "Shown rax", RT::Shown("rax", "000000a6b2fffb48"), "0000'00a6'b2ff'fb48");
    Expect(who, "Shown efl", RT::Shown("efl", "00000246"), "00000246  PF ZF IF");
    Expect(who, "Shown efl none", RT::Shown("efl", "00000000"), "00000000  -");
    Expect(who, "Shown efl all", RT::Shown("efl", "00000ed5"), "00000ed5  CF PF AF ZF SF IF DF OF");
    Expect(who, "Shown lldb rflags", RT::Shown("rflags", "0x0000000000000202"), "0x0000000000000202  IF");
    Expect(who, "Shown lldb rip", RT::Shown("rip", "0x00007ff6a1b2c3d4"), "0x0000'7ff6'a1b2'c3d4");
    Expect(who, "Shown C6747 A4", RT::Shown("A4", "0x1"), "0x1");
    Expect(who, "Shown C6747 pc", RT::Shown("pc", "0xc0001234"), "0xc0001234");
    // the Generated assembly pane: c90 -g for Windows, its .FILE and .LINE
    array<String^>^ win = File::ReadAllLines(Path::Combine(dir, "case\\account-win.s"));
    String^ src = "D:\\work\\c-bank\\account.c";
    Expect(who, "Find win 11", At(win, AL::Find(win, src, 11)), "166: .LINE 11, 1");
    Expect(who, "Find win 7", At(win, AL::Find(win, src, 7)), "96: .LINE 7, 1");
    Expect(who, "Find win 20", At(win, AL::Find(win, src, 20)), "239: .LINE 20, 1");
    Expect(who, "Find win 12 (no code: 11's)", At(win, AL::Find(win, src, 12)), "166: .LINE 11, 1");
    Expect(who, "Find win 5 (before any)", At(win, AL::Find(win, src, 5)), "-1");
    Expect(who, "Find win by slashes", At(win, AL::Find(win, "D:/work/c-bank/account.c", 15)), "193: .LINE 15, 1");
    Expect(who, "Find win other folder", At(win, AL::Find(win, "D:\\elsewhere\\account.c", 15)), "-1");
    Expect(who, "Find win main.c", At(win, AL::Find(win, "D:\\work\\c-bank\\main.c", 15)), "-1");
    Expect(who, "NextMark win after 11", At(win, AL::NextMark(win, 166)), "180: .LINE 14, 1");
    // c90 -g for the C6747, cl6x's .dwpsn with the file's name alone
    array<String^>^ c6x = File::ReadAllLines(Path::Combine(dir, "case\\account-c6747.s"));
    Expect(who, "Find c6747 11", At(c6x, AL::Find(c6x, src, 11)), "139: .dwpsn\tfile \"account.c\",line 11,column 1,is_stmt,isa 0");
    Expect(who, "Find c6747 20 (its first)", At(c6x, AL::Find(c6x, src, 20)), "250: .dwpsn\tfile \"account.c\",line 20,column 5,is_stmt,isa 0");
    Expect(who, "Find c6747 24 (no code: 23's)", At(c6x, AL::Find(c6x, src, 24)), "327: .dwpsn\tfile \"account.c\",line 23,column 1,is_stmt,isa 0");
    Expect(who, "NextMark c6747 after 20", At(c6x, AL::NextMark(c6x, 250)), "278: .dwpsn\tfile \"account.c\",line 20,column 29,is_stmt,isa 0");
    Expect(who, "NextMark at the end", AL::NextMark(c6x, c6x->Length - 1).ToString(), c6x->Length.ToString());
    // gas: .file and .loc, a relative path
    array<String^>^ gas = gcnew array<String^>{ "\t.file\t1 \"src/acc.c\"", "acc_open:", "\t.loc\t1 7 0", "\tpushq\t%rbp", "\t.loc 1 9 5", "\tret" };
    Expect(who, "Find gas 9", At(gas, AL::Find(gas, "D:\\x\\src\\acc.c", 9)), "4: .loc 1 9 5");
    Expect(who, "Find gas 8", At(gas, AL::Find(gas, "D:\\x\\src\\acc.c", 8)), "2: .loc\t1 7 0");
    Expect(who, "NextMark gas", At(gas, AL::NextMark(gas, 2)), "4: .loc 1 9 5");
}

int main(array<String^>^ args)
{
    String^ dir = args->Length > 0 ? args[0] : ".";
    Cases<Gride::Services::DebugAddress, Gride::Services::RegisterText, Gride::Services::AsmLines>("Black", dir);
    Cases<Gride::DebugAddress, Gride::RegisterText, Gride::AsmLines>("Grey", dir);
    Console::WriteLine("debug-format: {0} of {1} cases as expected", ran - wrong, ran);
    return wrong > 0 ? 1 : 0;
}
