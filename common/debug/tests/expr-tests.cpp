// expr-tests - common\debug\Expr.cpp, the debuggers' one C expression evaluator (WP3.3, the full-scale audit's D17), on
// a program of its own: a small memory, its variables and types, and two machines' sizes - Windows x64's (8-byte
// pointers, 8-byte size_t) and the C6747's (4 and 4). Each case is an expression and the text the result is shown as:
//   "<type> <value>"   an rvalue, or an lvalue of a scalar read (C's type name, Expr's text of the value)
//   "@<type> 0x<address>"  an lvalue of an aggregate, which the debugger itself shows
//   "!<message>"       an error
// The acceptance's four - alice.balance + 1, a == 25, sizeof(struct account), (char)x - and a condition i == 7 among
// them. run.cmd builds it with cl and runs it; it says each case that is wrong, and exits 1 if one is.
#include "../Expr.h"

#include <cstdio>
#include <cstring>
#include <map>
#include <string>
#include <vector>

using namespace gride::expr;

static int wrong = 0, ran = 0;

// ---- the program: memory from 0x1000, its types and variables -------------------------------------------------
class Program : public Host {
public:
    explicit Program(bool c6747) : c6747_(c6747) {
        m_.pointerSize = c6747 ? 4 : 8;
        m_.sizeTSize = c6747 ? 4 : 8;
        m_.longSize = 4;
        m_.longDoubleSize = 8;
        mem_.assign(0x400, 0);
        const int ps = m_.pointerSize;
        // struct account { char name[16]; double balance; int id; }  - 32 bytes (padding to 8)
        account_ = record("struct account", 32, 1);
        // struct node { int v; struct node *next; }
        node_ = record("struct node", c6747 ? 8 : 16, 2);
        // typedef double Money; class Rect (C++'s name alone)
        money_ = basicType("double", m_);
        // the variables
        put("alice", account_, 0x1000);
        write(0x1000, "Alice", 6);
        putReal(0x1010, 100.5);
        putInt(0x1018, 4, 7);
        put("a", basicType("int", m_), 0x1100); putInt(0x1100, 4, 25);
        put("x", basicType("int", m_), 0x1104); putInt(0x1104, 4, 321);       // (char)321 is 65, 'A'
        put("i", basicType("int", m_), 0x1108); putInt(0x1108, 4, 7);
        put("neg", basicType("int", m_), 0x110c); putInt(0x110c, 4, static_cast<uint64_t>(-5));
        put("u", basicType("unsigned int", m_), 0x1110); putInt(0x1110, 4, 3000000000u);
        put("s", basicType("short", m_), 0x1114); putInt(0x1114, 2, static_cast<uint64_t>(-2));
        put("c", basicType("char", m_), 0x1116); putInt(0x1116, 1, 0xff);
        put("d", basicType("double", m_), 0x1118); putReal(0x1118, 2.5);
        put("f", basicType("float", m_), 0x1120); { float v = 0.5f; write(0x1120, &v, 4); }
        put("ll", basicType("long long", m_), 0x1128); putInt(0x1128, 8, 0x100000000ull);
        TypeRef ints = arrayOf(basicType("int", m_), 5);
        put("arr", ints, 0x1140);
        for (int k = 0; k < 5; k++) putInt(0x1140 + 4 * static_cast<uint64_t>(k), 4, static_cast<uint64_t>(10 * (k + 1)));
        put("p", pointerTo(account_, m_), 0x1160); putInt(0x1160, static_cast<size_t>(ps), 0x1000);
        put("np", pointerTo(account_, m_), 0x1168); putInt(0x1168, static_cast<size_t>(ps), 0);
        put("ip", pointerTo(basicType("int", m_), m_), 0x1170); putInt(0x1170, static_cast<size_t>(ps), 0x1144);
        put("head", pointerTo(node_, m_), 0x1178); putInt(0x1178, static_cast<size_t>(ps), 0x1200);
        // two nodes: {1, &second}, {2, 0}
        putInt(0x1200, 4, 1); putInt(0x1200 + (c6747 ? 4 : 8), static_cast<size_t>(ps), 0x1220);
        putInt(0x1220, 4, 2); putInt(0x1220 + (c6747 ? 4 : 8), static_cast<size_t>(ps), 0);
        put("cash", money_, 0x1180); putReal(0x1180, 12.25);
        put("flag", basicType("bool", m_), 0x1188); putInt(0x1188, 1, 1);
        put("text", pointerTo(basicType("char", m_), m_), 0x1190); putInt(0x1190, static_cast<size_t>(ps), 0x1000);
        // a reference to a (C++'s int &)
        std::shared_ptr<Type> ref = std::make_shared<Type>(*pointerTo(basicType("int", m_), m_));
        ref->isReference = true; ref->name = "int &";
        put("r", ref, 0x1198); putInt(0x1198, static_cast<size_t>(ps), 0x1100);
        // a variable the program keeps in a register: its place is the host's own
        held_ = true;
    }

    Model model() const override { return m_; }

    bool variable(const std::string &name, Value &out) override {
        if (name == "inreg") {
            out.ok = true; out.lvalue = true; out.held = true; out.type = basicType("int", m_); out.address = 0x13f0;
            putInt(0x13f0, 4, 99);
            return true;
        }
        std::map<std::string, std::pair<TypeRef, uint64_t> >::const_iterator v = vars_.find(name);
        if (v == vars_.end()) { out.error = "No symbol \"" + name + "\" in current context."; return false; }
        out.ok = true; out.lvalue = true; out.type = v->second.first; out.address = v->second.second;
        return true;
    }

    bool registerNamed(const std::string &name, Value &out) override {
        if (name == "rsp" || name == "sp") { out.ok = true; out.type = basicType("unsigned long long", m_); out.bits = 0x1100; return true; }
        if (name == "A4") { out.ok = true; out.type = basicType("int", m_); out.bits = static_cast<uint64_t>(-3); return true; }
        return false;
    }

    TypeRef typeNamed(const std::string &name) override {
        if (name == "struct account" || name == "account") return account_;
        if (name == "struct node") return node_;
        if (name == "Money") return money_;
        return nullptr;
    }

    bool member(const Type &record, const std::string &name, uint64_t &offset, TypeRef &type) override {
        if (record.host == 1) {
            if (name == "name") { offset = 0; type = arrayOf(basicType("char", m_), 16); return true; }
            if (name == "balance") { offset = 16; type = basicType("double", m_); return true; }
            if (name == "id") { offset = 24; type = basicType("int", m_); return true; }
        }
        if (record.host == 2) {
            if (name == "v") { offset = 0; type = basicType("int", m_); return true; }
            if (name == "next") { offset = c6747_ ? 4 : 8; type = pointerTo(node_, m_); return true; }
        }
        return false;
    }

    bool read(uint64_t address, void *to, size_t n) override {
        if (address < 0x1000 || address + n > 0x1000 + mem_.size()) return false;
        std::memcpy(to, &mem_[static_cast<size_t>(address - 0x1000)], n);
        return true;
    }

    bool checkBounds() const override { return c6747_; }   // the shell refuses an index past an array's end; gride-dbg reads it

private:
    bool c6747_, held_ = false;
    Model m_;
    std::vector<unsigned char> mem_;
    std::map<std::string, std::pair<TypeRef, uint64_t> > vars_;
    TypeRef account_, node_, money_;

    TypeRef record(const std::string &name, uint64_t size, uint64_t id) {
        std::shared_ptr<Type> t = std::make_shared<Type>();
        t->kind = Type::Record; t->size = size; t->name = name; t->hosted = true; t->host = id;
        return t;
    }
    TypeRef arrayOf(const TypeRef &e, uint64_t n) {
        std::shared_ptr<Type> t = std::make_shared<Type>();
        t->kind = Type::Array; t->target = e; t->count = n; t->size = e->size * n;
        t->name = e->name + " [" + std::to_string(n) + "]";
        return t;
    }
    void put(const std::string &name, const TypeRef &t, uint64_t at) { vars_[name] = std::make_pair(t, at); }
    void write(uint64_t at, const void *from, size_t n) { std::memcpy(&mem_[static_cast<size_t>(at - 0x1000)], from, n); }
    void putInt(uint64_t at, size_t n, uint64_t v) { for (size_t k = 0; k < n; k++) mem_[static_cast<size_t>(at - 0x1000 + k)] = static_cast<unsigned char>(v >> (8 * k)); }
    void putReal(uint64_t at, double d) { write(at, &d, 8); }
};

static std::string shown(const Value &v0, Host &h) {
    if (!v0.ok) return "!" + v0.error;
    Value v = load(v0, h);
    if (!v.ok) return "!" + v.error;
    if (v.lvalue) { char b[32]; std::snprintf(b, sizeof b, " 0x%llx", static_cast<unsigned long long>(v.address)); return "@" + v.type->name + b; }
    return v.type->name + " " + text(v);
}

static void expect(const char *who, Host &h, const std::string &e, const std::string &want) {
    ran++;
    const std::string got = shown(evaluate(e, h), h);
    if (got == want) return;
    wrong++;
    std::printf("%s: %s gave [%s], not [%s]\n", who, e.c_str(), got.c_str(), want.c_str());
}

static void expectSyntax(const std::string &e, bool good) {
    ran++;
    const std::string err = syntaxError(e);
    if (err.empty() == good) return;
    wrong++;
    std::printf("syntax: [%s] %s%s\n", e.c_str(), good ? "refused: " : "taken", err.c_str());
}

static void expectTruth(const char *who, Host &h, const std::string &e, int want) {
    ran++;
    bool yes = false;
    std::string why;
    const int got = truth(evaluate(e, h), h, yes, why) ? (yes ? 1 : 0) : -1;
    if (got == want) return;
    wrong++;
    std::printf("%s: truth of %s gave %d (%s), not %d\n", who, e.c_str(), got, why.c_str(), want);
}

static void both(Program &win, Program &c6x, const std::string &e, const std::string &want) {
    expect("x64", win, e, want);
    expect("c6747", c6x, e, want);
}

int main() {
    Program win(false), c6x(true);

    // ---- the acceptance's four, and the condition ----
    both(win, c6x, "alice.balance + 1", "double 101.5");
    both(win, c6x, "a == 25", "int 1");
    both(win, c6x, "a == 26", "int 0");
    expect("x64", win, "sizeof(struct account)", "unsigned long long 32");
    expect("c6747", c6x, "sizeof(struct account)", "unsigned int 32");
    both(win, c6x, "(char)x", "char 65 'A'");
    expectTruth("x64", win, "i == 7", 1);
    expectTruth("c6747", c6x, "i == 7", 1);
    expectTruth("x64", win, "i == 8", 0);

    // ---- arithmetic: C's types and its integer rules ----
    both(win, c6x, "1 + 2 * 3", "int 7");
    both(win, c6x, "(1 + 2) * 3", "int 9");
    both(win, c6x, "a * 2 - 1", "int 49");
    both(win, c6x, "a / 2", "int 12");
    both(win, c6x, "a % 7", "int 4");
    both(win, c6x, "-a", "int -25");
    both(win, c6x, "neg / 2", "int -2");
    both(win, c6x, "neg % 2", "int -1");
    both(win, c6x, "a / 2.0", "double 12.5");
    both(win, c6x, "d * 2", "double 5");
    both(win, c6x, "f + 1", "float 1.5");
    both(win, c6x, "u + 1", "unsigned int 3000000001");
    both(win, c6x, "u > a", "int 1");
    both(win, c6x, "neg < u", "int 0");                 // -5 is converted to unsigned, as C converts it
    both(win, c6x, "neg < 0", "int 1");
    both(win, c6x, "s", "short -2");
    both(win, c6x, "s + 1", "int -1");                  // promoted
    both(win, c6x, "c", "char -1");
    both(win, c6x, "(unsigned char)c", "unsigned char 255");
    both(win, c6x, "ll + 1", "long long 4294967297");
    both(win, c6x, "2147483647 + 1", "int -2147483648");
    both(win, c6x, "2147483648", "long long 2147483648");
    both(win, c6x, "0xffffffff", "unsigned int 4294967295");
    both(win, c6x, "25u", "unsigned int 25");
    both(win, c6x, "0n25", "int 25");
    both(win, c6x, "017", "int 15");
    both(win, c6x, "'A'", "int 65");
    both(win, c6x, "'\\n'", "int 10");
    both(win, c6x, "1 << 4 | 1", "int 17");
    both(win, c6x, "~0", "int -1");
    both(win, c6x, "6 & 3 ^ 1", "int 3");
    both(win, c6x, "!a", "int 0");
    both(win, c6x, "!np", "int 1");
    both(win, c6x, "a > 3 && i < 10", "int 1");
    both(win, c6x, "a > 30 || i == 7", "int 1");
    both(win, c6x, "a ? 1 : 2", "int 1");
    both(win, c6x, "np ? np->id : -1", "int -1");       // the arm not taken is not evaluated
    both(win, c6x, "np && np->id == 7", "int 0");
    both(win, c6x, "(double)a / 2", "double 12.5");
    both(win, c6x, "(int)d", "int 2");
    both(win, c6x, "(int)-2.7", "int -2");
    both(win, c6x, "(bool)a", "bool true");
    both(win, c6x, "(short)70000", "short 4464");
    both(win, c6x, "(unsigned)neg", "unsigned int 4294967291");
    both(win, c6x, "true + 1", "int 2");
    both(win, c6x, "flag", "bool true");
    both(win, c6x, "cash * 2", "double 24.5");          // a typedef's type
    both(win, c6x, "(Money)a", "double 25");

    // ---- members, indexes, pointers ----
    both(win, c6x, "alice.id", "int 7");
    both(win, c6x, "p->balance", "double 100.5");
    both(win, c6x, "(*p).id", "int 7");
    both(win, c6x, "p.id", "int 7");                    // gdb's leniency: '.' on a pointer to a struct
    both(win, c6x, "alice.name[0]", "char 65 'A'");
    both(win, c6x, "alice.name[1] == 'l'", "int 1");
    both(win, c6x, "arr[2]", "int 30");
    both(win, c6x, "arr[1 + 2] - arr[0]", "int 30");
    both(win, c6x, "*arr", "int 10");
    both(win, c6x, "*(arr + 4)", "int 50");
    both(win, c6x, "ip[1]", "int 30");
    both(win, c6x, "*ip", "int 20");
    expect("x64", win, "ip - arr", "long long 1");
    expect("c6747", c6x, "ip - arr", "int 1");
    both(win, c6x, "head->next->v", "int 2");
    both(win, c6x, "head->next->next == 0", "int 1");
    both(win, c6x, "head->next->next == NULL", "int 1");
    both(win, c6x, "head != nullptr", "int 1");
    both(win, c6x, "r + 1", "int 26");                  // a reference is what it refers to
    both(win, c6x, "inreg + 1", "int 100");
    expect("x64", win, "sizeof(alice)", "unsigned long long 32");
    expect("x64", win, "sizeof arr", "unsigned long long 20");
    expect("x64", win, "sizeof(int *)", "unsigned long long 8");
    expect("c6747", c6x, "sizeof(int *)", "unsigned int 4");
    expect("c6747", c6x, "sizeof(long long)", "unsigned int 8");
    expect("c6747", c6x, "sizeof(struct node)", "unsigned int 8");
    expect("x64", win, "sizeof(struct node)", "unsigned long long 16");
    expect("x64", win, "sizeof(char)", "unsigned long long 1");
    both(win, c6x, "alice", "@struct account 0x1000");
    both(win, c6x, "*p", "@struct account 0x1000");
    both(win, c6x, "alice.name", "char * 0x1000");                       // an array read is a pointer to it
    expect("x64", win, "&alice", "struct account * 0x1000");
    expect("x64", win, "&alice.balance", "double * 0x1010");
    expect("x64", win, "(char *)p", "char * 0x1000");
    expect("x64", win, "(struct account *)ip", "struct account * 0x1144");
    expect("x64", win, "((struct account *)0x1000)->id", "int 7");
    expect("c6747", c6x, "*(int *)0x1100", "int 25");
    expect("x64", win, "&arr", "int (*)[5] 0x1140");
    expect("x64", win, "&p", "struct account ** 0x1160");
    expect("x64", win, "p + 1", "struct account * 0x1020");
    expect("c6747", c6x, "ip + 1", "int * 0x1148");
    expect("x64", win, "text", "char * 0x1000");
    expect("x64", win, "*text", "char 65 'A'");

    // ---- registers ----
    expect("x64", win, "@rsp", "unsigned long long 4352");
    expect("x64", win, "*(int *)@rsp", "int 25");
    expect("x64", win, "@rsp + 8", "unsigned long long 4360");
    expect("c6747", c6x, "$A4 * 2", "int -6");
    expect("c6747", c6x, "$sp", "unsigned long long 4352");

    // ---- refusals ----
    both(win, c6x, "nosuch + 1", "!No symbol \"nosuch\" in current context.");
    both(win, c6x, "alice.nosuch", "!There is no member named nosuch.");
    both(win, c6x, "a / 0", "!Division by zero");
    both(win, c6x, "a % (i - 7)", "!Division by zero");
    both(win, c6x, "*a", "!Attempt to take contents of a non-pointer value.");
    both(win, c6x, "&inreg", "!Attempt to take address of value not located in memory.");
    both(win, c6x, "&5", "!Attempt to take address of value not located in memory.");
    both(win, c6x, "a.b", "!Attempt to extract a component of a value that is not a structure.");
    both(win, c6x, "a[1]", "!cannot subscript something of type `int'");
    both(win, c6x, "alice + 1", "!Argument to arithmetic operation not a number or boolean.");
    both(win, c6x, "(struct account)a", "!Invalid cast.");
    both(win, c6x, "sizeof(struct nosuch)", "!No struct type named nosuch.");
    both(win, c6x, "np->id", "!Cannot access memory at address 0x18");
    both(win, c6x, "d % 2", "!Integral type expected for operator %.");
    both(win, c6x, "a = 3", "!'=' changes the program: a watch or a condition only reads it (set a variable with the debugger's own command)");
    both(win, c6x, "a == ", "!A syntax error in expression, near `'.");
    both(win, c6x, "(a", "!A syntax error in expression, near `'.");
    both(win, c6x, "a b", "!A syntax error in expression, near `b'.");
    both(win, c6x, "a # b", "!Invalid character '#' in expression.");
    both(win, c6x, "", "!A syntax error in expression, near `'.");
    expect("c6747", c6x, "arr[5]", "!Index 5 is out of range: the array has 5 elements.");
    expect("x64", win, "@nosuch", "!Bad register error at '@nosuch'");
    expect("c6747", c6x, "$nosuch", "!There is no register named $nosuch.");
    expectTruth("x64", win, "alice", -1);

    // ---- the syntax alone, as a breakpoint's condition is checked when it is set ----
    expectSyntax("i == 7", true);
    expectSyntax("p->balance > 100.0 && !flag", true);
    expectSyntax("(struct account *)q", true);
    expectSyntax("(Money)x + 1", true);
    expectSyntax("(Money *)x", true);
    expectSyntax("sizeof(struct account) == 32", true);
    expectSyntax("sizeof x", true);
    expectSyntax("a ? b : c ? d : e", true);
    expectSyntax("arr[i] != 'x'", true);
    expectSyntax("@rsp != 0", true);
    expectSyntax("geo::depth > 2", true);
    expectSyntax("(a) - b", true);
    expectSyntax("i == ", false);
    expectSyntax("i = 7", false);
    expectSyntax("i++", false);
    expectSyntax("f(1)", false);
    expectSyntax("a, b", false);
    expectSyntax("(int", false);
    expectSyntax("\"text\"", false);
    expectSyntax("", false);

    std::printf("expr-tests: %d of %d cases as expected\n", ran - wrong, ran);
    return wrong > 0 ? 1 : 0;
}
