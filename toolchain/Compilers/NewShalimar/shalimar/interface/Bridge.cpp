// Bridge.cpp - 2026-12-25 - G. R. Akhtar
// Writes the bridges, in C++11 for C as for C++. The C++ compiler checks each declaration against the
// real header; #line makes it answer in terms of the Shalimar source.
// ISO C++14.
#include "Bridge.h"
#include "Text.h"
#include "Tools.h"
#include "Views.h"

#include <utility>

namespace shalimar {

namespace {

std::string cType(const Type* type) {
    return type == Type::realType() ? "double" : type == Type::charType() ? "char" : "int";
}

// The header has the function's name. Never in quotes: the compiler would look first beside the bridge, where a
// header of the same name may be another. Between angles it looks first in the declaration's own folder.
std::string includeLine(const ForeignFunction& f) { return "#include <" + f.name + ".h>\n"; }

const char* const kNamespace = "shalimar_bridge::";

std::string numbered(const char* stem, std::vector<Taken>::size_type i) { return stem + decimal(static_cast<std::int64_t>(i)); }

void add(std::string& list, const std::string& item) { list += (list.empty() ? "" : ", ") + item; }

// How a parameter's argument is handed to C or C++: an object that turns into what the function takes.
std::string viewOf(const Taken& input) {
    const std::string type = cType(input.type->scalar());
    const int rank = input.type->rank();
    const auto is = [](bool yes) { return yes ? ", true" : ", false"; };
    std::string view;
    if (rank == 0) view = (input.isCount ? "Count<" : type == "double" ? "Real<" : type == "char" ? "Char<" : "Int<") + type;
    else if (type == "char" && rank == 2) view = "Page<char" + std::string(is(!input.counts[0].empty())) + is(!input.counts[1].empty());
    else view = (rank == 2 ? "Table<" : type == "char" ? "Text<" : "List<") + type + is(!input.counts[0].empty() && !input.counts[rank - 1].empty());
    if (rank == 1 && type == "char") view += is(input.isLiteral);
    return kNamespace + view + ">";
}

// The bridge's own function, but for the call: its heading, what it does before and after, and the arguments.
struct Crossing {
    std::string heading, before, arguments, after;
    std::string bare;   // the arguments as plain values, for a call that is only looked at
};

// An enum passes for an int among templates, and is told from one by a plain call.
std::string bareOf(const Taken& input, const std::string& type, const std::string& variable, const std::string& view, bool cpp) {
    if (input.type->isArray()) return cpp ? view : "static_cast<" + type + (input.type->rank() == 2 ? " **" : " *") + ">(nullptr)";
    if (input.byReference) return cpp ? variable : "&" + variable;
    return type + "()";
}

// A count is no argument of the program's: it is read off the array that it counts.
std::string countOf(const ForeignFunction& f, const std::string& count) {
    for (std::vector<Taken>::size_type i = 0; i < f.taken.size(); ++i)
        for (std::vector<std::string>::size_type axis = 0; axis < f.taken[i].counts.size(); ++axis)
            if (f.taken[i].counts[axis] == count)
                return "shm_array_dim(" + numbered("shm_a", i) + ", " + decimal(static_cast<long>(axis)) + ")";
    return "0";
}

Crossing crossingOf(const ForeignFunction& f, const std::string& name) {
    Crossing made;
    for (std::vector<Taken>::size_type i = 0; i < f.taken.size(); ++i) {
        const Taken& input = f.taken[i];
        const std::string type = cType(input.type->scalar());
        const std::string a = numbered("shm_a", i);
        const std::string p = numbered("shm_p", i);
        const bool isChar = type == "char";
        const bool cpp = f.language == Prototype::Cpp11;
        add(made.bare, bareOf(input, type, a, viewOf(input) + "{" + p + ", " + a + "}", cpp));
        if (input.isCount) {
            add(made.arguments, viewOf(input) + "{" + countOf(f, input.name) + "}");
            continue;
        }
        if (input.type->isArray()) {
            const bool table = input.type->rank() == 2;
            const std::string pointer = type + (table ? " **" : " *");
            add(made.heading, "const ShmArray *" + a);
            made.before += " " + pointer + p + " = reinterpret_cast<" + pointer + ">(shm_lend" + (table ? "_rows(" : "(") + a + "));";
            made.after += table ? " shm_lend_rows_end(" + a + ", reinterpret_cast<void **>(" + p + "), " + name + ");"
                                : " shm_lend_end(" + a + ", " + name + ");";
            add(made.arguments, viewOf(input) + "{" + p + ", " + a + "}");
            continue;
        }
        // A char by reference is its own byte: a variable's is the first of its int, on every target here.
        add(made.heading, (isChar && !input.byReference ? "int" : type) + (input.byReference ? " &" : " ") + a);
        if (input.byReference) add(made.arguments, cpp ? a : kNamespace + ("Address<" + type + ">{" + a + "}"));
        else add(made.arguments, viewOf(input) + "{" + (isChar ? "static_cast<unsigned char>(" + a + ")" : a) + "}");
    }
    return made;
}

// A function is called through templates, tried in turn: with the views; where overloads make that
// ambiguous, with the very types, whose braces refuse a loss; and last a call that cannot be made,
// for the C++ compiler to explain.
struct Ways {
    std::string types, heading, viewed, exact, braced;
};

// The ways, with the argument at 'place' given as 'given' instead.
Ways waysOf(const ForeignFunction& f, std::vector<Taken>::size_type place, const std::string& given) {
    Ways ways;
    for (std::vector<Taken>::size_type i = 0; i < f.taken.size(); ++i) {
        const Taken& input = f.taken[i];
        const std::string v = numbered("shm_v", i);
        const bool isLent = input.byReference && f.language == Prototype::Cpp11;
        const bool isNumber = !input.type->isArray() && !input.byReference;
        add(ways.types, "class " + numbered("V", i));
        add(ways.heading, numbered("V", i) + (isLent ? " &" : " ") + v);
        add(ways.viewed, i == place ? given : v);
        add(ways.exact, i == place ? given : isNumber ? v + ".exact()" : v);
        add(ways.braced, isNumber ? "{" + v + ".exact()}" : v);
    }
    if (place == f.taken.size() && !given.empty()) {
        add(ways.viewed, given);
        add(ways.exact, given);
    }
    return ways;
}

struct Test {
    std::vector<Taken>::size_type place;
    std::string given, message;
};

// Calls that a sound declaration's function refuses.
std::vector<Test> testsOf(const ForeignFunction& f) {
    const std::string stranger = kNamespace + std::string("Stranger<V0>()");
    std::vector<Test> tests;
    for (std::vector<Taken>::size_type i = 0; i < f.taken.size(); ++i) {
        const Taken& input = f.taken[i];
        if (!input.byReference)
            tests.push_back(Test{i, stranger, "the function takes anything at all for '" + input.name + "', so nothing can be checked"});
        else if (f.language == Prototype::Cpp11)
            tests.push_back(Test{i, numbered("V", i) + "(" + numbered("shm_v", i) + ")",
                                 "'&" + input.name + "' is declared, and the function takes it by value"});
    }
    tests.push_back(Test{f.taken.size(), stranger, "the function takes any number of arguments, so nothing can be checked"});
    return tests;
}

// The type of what a call answers, as a value: an answer by reference is read before what it refers to goes.
std::string valueOf(const std::string& call) { return "typename std::decay<decltype(" + call + ")>::type"; }

std::string templatesFor(const ForeignFunction& f, const std::string& caller, const std::vector<Test>& tests) {
    const Ways ways = waysOf(f, f.taken.size(), "");
    const std::string open = "template <" + ways.types + "> ";
    const std::string rank = std::string(", ") + kNamespace;
    const std::string viewed = f.foreignName + "(" + ways.viewed + ")";
    const std::string exact = f.foreignName + "(" + ways.exact + ")";
    const bool answers = !f.outputs.empty();
    std::string text = open + "auto " + caller + "(" + ways.heading + rank + "First) -> " + valueOf(viewed) + " { return " + viewed + "; } " +
                       open + "auto " + caller + "(" + ways.heading + rank + "Second) -> " + valueOf(exact) + " { return " + f.foreignName + "(" + ways.braced + "); } " +
                       open + (answers ? "int " : "void ") + caller + "(" + ways.heading + rank + "Third) { " + viewed + ";" + (answers ? " return 0; }" : " }");
    for (std::vector<Test>::size_type i = 0; i < tests.size(); ++i) {
        const Ways tried = waysOf(f, tests[i].place, tests[i].given);
        const std::string test = numbered((caller + "_").c_str(), i);
        const std::string yes = "), std::true_type()); ";
        text += " " + open + "auto " + test + "(" + ways.heading + rank + "First) -> decltype(void(" + f.foreignName + "(" + tried.viewed + ")" + yes +
                open + "auto " + test + "(" + ways.heading + rank + "Second) -> decltype(void(" + f.foreignName + "(" + tried.exact + ")" + yes +
                open + "std::false_type " + test + "(" + ways.heading + rank + "Third);";
    }
    return text + "\n";
}

std::string crossing(const ForeignFunction& f) {
    const std::string name = "\"" + f.name + "\"";
    const Crossing made = crossingOf(f, name);
    const bool viaTemplates = !f.taken.empty();
    const std::string caller = "shmc_" + f.name;
    const std::string rank = std::string(", ") + kNamespace + "First()";
    const std::string call = viaTemplates ? caller + "(" + made.arguments + rank + ")" : f.foreignName + "()";

    std::string body = made.before;
    const std::vector<Test> tests = viaTemplates ? testsOf(f) : std::vector<Test>();
    for (std::vector<Test>::size_type i = 0; i < tests.size(); ++i)
        body += " static_assert(!std::remove_reference<decltype(" + numbered((caller + "_").c_str(), i) + "(" + made.arguments + rank +
                "))>::type::value, \"" + tests[i].message + "\");";

    const std::string look = valueOf(f.foreignName + "(" + made.bare + ")");
    body += f.outputs.empty() ? " static_cast<void>(std::is_void<" + look + ">::value);"
                              : std::string(" ") + kNamespace + "answer_must_be_int_real_or_char(static_cast<" + look + " *>(nullptr));";

    const Type* output = f.outputs.empty() ? nullptr : f.outputs[0];
    const std::string answer = !output ? "void" : output == Type::realType() ? "double" : "int";
    if (output) {
        const char* const check = output == Type::realType() ? "answerReal" : output == Type::charType() ? "answerChar" : "answerInt";
        body += " const auto shm_r = " + call + ";" + made.after + " return " + kNamespace + check + "(shm_r);";
    } else {
        body += " static_assert(std::is_void<decltype(" + call + ")>::value, \"declared <>, and the function answers something\");";
        body += " " + call + ";" + made.after;
    }

    return (viaTemplates ? templatesFor(f, caller, tests) : "\n") + "extern \"C\" " + answer + " " + bridgeSymbol(f.name) + "(" + made.heading + ") { try {" +
           body + " } catch (const std::exception &e) { shm_foreign_threw(" + name + ", e.what()); } catch (...) { shm_foreign_threw(" + name +
           ", \"something that is no std::exception\"); }" + (output ? " return 0;" : "") + " }\n";
}

// Every line of the views stands for the declaration's line: what a view refuses is a fault of that line.
std::string placedAt(const std::string& mark, const std::string& text) {
    std::string placed;
    for (std::string::size_type at = 0; at < text.size();) {
        const std::string::size_type end = text.find('\n', at);
        const std::string::size_type next = end == std::string::npos ? text.size() : end + 1;
        placed += mark + text.substr(at, next - at);
        at = next;
    }
    return placed;
}

}

std::string bridgeSymbol(const std::string& name) { return "shmx_" + name; }

std::vector<Bridge> writeBridges(const std::vector<ForeignFunction>& functions, const Source& source) {
    std::vector<Bridge> bridges;
    for (const ForeignFunction& f : functions) {
        const SourceLine& line = source.at(f.line);
        const std::string file = source.files[line.file];
        // the file by the name the compiler's own messages give it, so that a refusal is found where they are
        const std::string mark = "#line " + decimal(line.number) + " \"" + file + "\"\n";
        const bool isC = f.language == Prototype::C90;
        // Both lines of a crossing answer for the one line of its declaration.
        const std::string text = crossing(f);
        const std::string::size_type second = text.find('\n') + 1;
        bridges.push_back(Bridge{folderOf(file), f.name,
                                 placedAt(mark, kViews) + mark + (isC ? "extern \"C\" {\n" + mark : "") + includeLine(f) + (isC ? "}\n" : "") +
                                     "#if " + kWordsChanged + "\n" + mark +
                                     "#error the header gives a word of C++ another meaning, so nothing can be checked\n#endif\n" +
                                     mark + text.substr(0, second) + mark + text.substr(second),
                                 std::vector<Probe>()});
        if (isC && f.taken.empty()) {
            const std::string open = includeLine(f) + "void shm_probe(void) { " + f.foreignName;
            bridges.back().probes.push_back(Probe{f.name, file + ":" + decimal(line.number), open + "(); }\n", open + "(0); }\n"});
        }
    }
    return bridges;
}

}
