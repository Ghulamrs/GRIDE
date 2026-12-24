#include "ccsxml.h"

#include <cstdio>
#include <cstdlib>

#include "../path.h"

namespace editor {
namespace ccs {

std::string XmlNode::attribute(const std::string& key, const std::string& fallback) const {
    for (size_t i = 0; i < attributes.size(); ++i)
        if (attributes[i].first == key) return attributes[i].second;
    return fallback;
}

bool XmlNode::has(const std::string& key) const {
    for (size_t i = 0; i < attributes.size(); ++i)
        if (attributes[i].first == key) return true;
    return false;
}

const XmlNode* XmlNode::child(const std::string& wanted) const {
    for (size_t i = 0; i < children.size(); ++i)
        if (children[i].name == wanted) return &children[i];
    return 0;
}

std::vector<const XmlNode*> XmlNode::all(const std::string& wanted) const {
    std::vector<const XmlNode*> out;
    for (size_t i = 0; i < children.size(); ++i)
        if (children[i].name == wanted) out.push_back(&children[i]);
    return out;
}

void XmlNode::find(const std::string& wanted, std::vector<const XmlNode*>& into) const {
    for (size_t i = 0; i < children.size(); ++i) {
        if (children[i].name == wanted) into.push_back(&children[i]);
        children[i].find(wanted, into);
    }
}

namespace {

void appendUtf8(std::string& out, unsigned long code) {
    if (code < 0x80) out += static_cast<char>(code);
    else if (code < 0x800) { out += static_cast<char>(0xC0 | (code >> 6)); out += static_cast<char>(0x80 | (code & 0x3F)); }
    else if (code < 0x10000) { out += static_cast<char>(0xE0 | (code >> 12)); out += static_cast<char>(0x80 | ((code >> 6) & 0x3F)); out += static_cast<char>(0x80 | (code & 0x3F)); }
    else if (code < 0x110000) {
        out += static_cast<char>(0xF0 | (code >> 18)); out += static_cast<char>(0x80 | ((code >> 12) & 0x3F));
        out += static_cast<char>(0x80 | ((code >> 6) & 0x3F)); out += static_cast<char>(0x80 | (code & 0x3F));
    }
}

// **The file's text as UTF-8**, whatever Eclipse or an editor saved it as: a UTF-8 byte-order mark taken off, and
// UTF-16 (FF FE or FE FF first) turned to UTF-8. Either was "line 1: expected '<'", and the project refused - a
// .project saved again in Notepad has the mark.
std::string asUtf8(const std::string& raw) {
    if (raw.size() >= 3 && static_cast<unsigned char>(raw[0]) == 0xEF && static_cast<unsigned char>(raw[1]) == 0xBB &&
        static_cast<unsigned char>(raw[2]) == 0xBF)
        return raw.substr(3);
    if (raw.size() < 2) return raw;
    const unsigned char a = static_cast<unsigned char>(raw[0]), b = static_cast<unsigned char>(raw[1]);
    const bool little = a == 0xFF && b == 0xFE, big = a == 0xFE && b == 0xFF;
    if (!little && !big) return raw;
    std::string out;
    for (size_t i = 2; i + 1 < raw.size(); i += 2) {
        unsigned long unit = little ? static_cast<unsigned char>(raw[i]) | (static_cast<unsigned char>(raw[i + 1]) << 8)
                                    : (static_cast<unsigned char>(raw[i]) << 8) | static_cast<unsigned char>(raw[i + 1]);
        if (unit >= 0xD800 && unit < 0xDC00 && i + 3 < raw.size()) {
            const unsigned long low = little ? static_cast<unsigned char>(raw[i + 2]) | (static_cast<unsigned char>(raw[i + 3]) << 8)
                                             : (static_cast<unsigned char>(raw[i + 2]) << 8) | static_cast<unsigned char>(raw[i + 3]);
            if (low >= 0xDC00 && low < 0xE000) { unit = 0x10000 + ((unit - 0xD800) << 10) + (low - 0xDC00); i += 2; }
        }
        appendUtf8(out, unit);
    }
    return out;
}

struct Reader {
    const std::string& text;
    size_t at;
    size_t line;
    std::string error;

    Reader(const std::string& t) : text(t), at(0), line(1) {}

    bool done() const { return at >= text.size(); }
    char peek(size_t ahead = 0) const { return at + ahead < text.size() ? text[at + ahead] : '\0'; }
    void take() { if (!done()) { if (text[at] == '\n') ++line; ++at; } }
    bool startsWith(const char* what) const { return text.compare(at, std::char_traits<char>::length(what), what) == 0; }
    void skipSpace() { while (!done() && (peek() == ' ' || peek() == '\t' || peek() == '\r' || peek() == '\n')) take(); }
    bool fail(const std::string& why) { if (error.empty()) error = "line " + std::to_string(line) + ": " + why; return false; }

    // Past `<?...?>`, `<!--...-->` and `<!...>`, which say nothing a reader here wants.
    bool skipNoise() {
        for (;;) {
            skipSpace();
            if (startsWith("<?")) { size_t end = text.find("?>", at); if (end == std::string::npos) return fail("unterminated <?"); while (at < end + 2) take(); }
            else if (startsWith("<!--")) { size_t end = text.find("-->", at); if (end == std::string::npos) return fail("unterminated comment"); while (at < end + 3) take(); }
            else if (startsWith("<!")) {
                // <!DOCTYPE x [ <!ENTITY ...> ]>: its subset holds '>'s of its own, so the end is the '>' after the ']'
                size_t end = text.find('>', at);
                const size_t open = text.find('[', at);
                if (open != std::string::npos && end != std::string::npos && open < end) {
                    const size_t close = text.find(']', open);
                    end = close == std::string::npos ? std::string::npos : text.find('>', close);
                }
                if (end == std::string::npos) return fail("unterminated <!");
                while (at < end + 1) take();
            }
            else return true;
        }
    }

    static bool nameChar(char c) {
        return (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') || (c >= '0' && c <= '9') ||
               c == '_' || c == '-' || c == '.' || c == ':';
    }

    std::string name() {
        std::string out;
        while (!done() && nameChar(peek())) { out += peek(); take(); }
        return out;
    }

    static std::string decoded(const std::string& raw) {
        std::string out;
        for (size_t i = 0; i < raw.size(); ++i) {
            if (raw[i] != '&') { out += raw[i]; continue; }
            size_t semi = raw.find(';', i);
            std::string entity = semi == std::string::npos ? std::string() : raw.substr(i + 1, semi - i - 1);
            if (entity == "quot") out += '"';
            else if (entity == "amp") out += '&';
            else if (entity == "lt") out += '<';
            else if (entity == "gt") out += '>';
            else if (entity == "apos") out += '\'';
            else if (entity.size() > 1 && entity[0] == '#') {
                long code = entity[1] == 'x' ? std::strtol(entity.c_str() + 2, 0, 16) : std::strtol(entity.c_str() + 1, 0, 10);
                // past ASCII too: &#xFC; is a letter of a name, and was dropped
                if (code > 0) appendUtf8(out, static_cast<unsigned long>(code));
            } else { out += raw[i]; continue; }
            i = semi;
        }
        return out;
    }

    static std::string trimmed(const std::string& s) {
        size_t a = s.find_first_not_of(" \t\r\n"), b = s.find_last_not_of(" \t\r\n");
        return a == std::string::npos ? std::string() : s.substr(a, b - a + 1);
    }

    bool element(XmlNode& node) {
        if (peek() != '<') return fail("expected '<'");
        take();
        node.name = name();
        if (node.name.empty()) return fail("an element needs a name");
        for (;;) {
            skipSpace();
            if (startsWith("/>")) { take(); take(); return true; }
            if (peek() == '>') { take(); break; }
            std::string key = name();
            if (key.empty()) return fail("bad attribute in <" + node.name + ">");
            skipSpace();
            if (peek() != '=') return fail("attribute " + key + " needs a value");
            take();
            skipSpace();
            char quote = peek();
            if (quote != '"' && quote != '\'') return fail("attribute " + key + " needs a quoted value");
            take();
            size_t end = text.find(quote, at);
            if (end == std::string::npos) return fail("unterminated attribute " + key);
            std::string value = text.substr(at, end - at);
            while (at < end + 1) take();
            node.attributes.push_back(std::make_pair(key, decoded(value)));
        }
        std::string body;
        for (;;) {
            if (done()) return fail("<" + node.name + "> is never closed");
            if (startsWith("</")) {
                take(); take();
                std::string closing = name();
                skipSpace();
                if (peek() != '>') return fail("bad close of " + closing);
                take();
                if (closing != node.name) return fail("</" + closing + "> closes <" + node.name + ">");
                node.text = decoded(trimmed(body));
                return true;
            }
            if (startsWith("<!--")) { if (!skipNoise()) return false; continue; }
            if (startsWith("<![CDATA[")) {
                // its text as it is, no entities in it (decoded() below would read a & of it as one: kept apart)
                const size_t end = text.find("]]>", at);
                if (end == std::string::npos) return fail("unterminated CDATA");
                for (size_t k = at + 9; k < end; ++k) body += text[k] == '&' ? std::string("&amp;") : std::string(1, text[k]);
                while (at < end + 3) take();
                continue;
            }
            if (peek() == '<') {
                node.children.push_back(XmlNode());
                if (!element(node.children.back())) return false;
                continue;
            }
            body += peek();
            take();
        }
    }
};

}

bool parseXml(const std::string& text, XmlNode& root, std::string& error) {
    root = XmlNode();
    const std::string utf8 = asUtf8(text);
    Reader in(utf8);
    if (!in.skipNoise()) { error = in.error; return false; }
    if (in.done()) { error = "the file is empty"; return false; }
    if (!in.element(root)) { error = in.error; return false; }
    if (!in.skipNoise()) { error = in.error; return false; }
    if (!in.done()) { error = "line " + std::to_string(in.line) + ": more than one root element"; return false; }
    return true;
}

bool readXmlFile(const std::string& file, XmlNode& root, std::string& error) {
    std::FILE* in = path::open(file, "rb");
    if (!in) { error = "cannot read " + file; return false; }
    std::string text;
    char chunk[4096];
    size_t got;
    while ((got = std::fread(chunk, 1, sizeof chunk, in)) > 0) text.append(chunk, got);
    std::fclose(in);
    if (!parseXml(text, root, error)) { error = file + ": " + error; return false; }
    return true;
}

}
}
