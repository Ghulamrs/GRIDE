// =============================================================================
//  SyntaxHighlighter.h - splits source text into coloured tokens
//
//  Driven entirely by LanguageSettings (keywords, types, comment markers) so
//  C90, C++11, Shalimar, assembly and linker files all use the same code.
//  The editor only ever colours the visible region with Tokenize().
// =============================================================================
#pragma once
#include "../Theme.h"
#include "../../Settings/GrideSettings.h"
#include "../../../../../common/CommentMarkers.h"   // a file of no language: its comments' markers, by its name

namespace Gride { namespace UI {

    using namespace Gride::Core;
    using namespace Gride::Settings;

    // Local and Global (2026-12-11): a name the project declares, as common\Symbols.h says, through Classifier
    public enum class TokenKind { Plain, Keyword, Type, String, Number, Comment, Preprocessor, Function, Local, Global };

    // what a plain identifier at a character index of the text is: Plain where nothing is known of it
    public delegate TokenKind IdentifierClass(String^ word, int index);

    public value struct Token
    {
        int Start;
        int Length;
        TokenKind Kind;
        Token(int s, int l, TokenKind k) { Start = s; Length = l; Kind = k; }
    };

    public ref class SyntaxHighlighter
    {
    public:
        SyntaxHighlighter(LanguageSettings^ lang) { Init(lang, nullptr); }
        // `path`: a file of no language (lang null) gets its comments greyed, by the markers its kind of file writes
        // (common\CommentMarkers.h - the same table as GRIDEm's Highlighter.mm), and nothing else coloured
        SyntaxHighlighter(LanguageSettings^ lang, String^ path) { Init(lang, path); }

        void Init(LanguageSettings^ lang, String^ path)
        {
            commentsOnly = false;
            quoted = false;
            lineFirst = false;
            lineComment2 = String::Empty;
            if (lang == nullptr && !String::IsNullOrEmpty(path))
            {
                std::string narrow;
                for each (wchar_t ch in path) narrow += ch < 128 ? static_cast<char>(ch) : '_';
                gride::comments::Markers m = gride::comments::markersFor(narrow);
                if (m.any())
                {
                    lang = gcnew LanguageSettings(Language::Other);
                    lang->Keywords->Clear(); lang->Types->Clear();
                    lang->LineComment = gcnew String(m.line);
                    lang->BlockCommentStart = gcnew String(m.blockStart);
                    lang->BlockCommentEnd = gcnew String(m.blockEnd);
                    lang->Preprocessor = false;
                    lineComment2 = gcnew String(m.line2);
                    lineFirst = m.lineFirst;
                    quoted = gride::comments::quotesSingle(m);
                    commentsOnly = true;
                }
            }
            // C90 has no `//`, but a `//` there (a header shared with C++, a C99 habit) reads as a comment all the same
            if (lang != nullptr && lang->Lang == Language::C90 && String::IsNullOrEmpty(lang->LineComment)) lineComment2 = "//";
            this->lang = lang;
            bool ci = lang != nullptr && (lang->Lang == Language::Assembly || lang->Lang == Language::LinkerCmd);
            StringComparer^ cmp = ci ? StringComparer::OrdinalIgnoreCase : StringComparer::Ordinal;
            keywords = gcnew HashSet<String^>(cmp);
            types = gcnew HashSet<String^>(cmp);
            if (lang != nullptr)
            {
                for each (String^ k in lang->Keywords) keywords->Add(k);
                for each (String^ k in lang->Types) types->Add(k);
            }
            dotIdents = lang != nullptr && (lang->Lang == Language::Assembly || lang->Lang == Language::LinkerCmd);
            // its block comment: the language's, and in assembly GNU's `/* */` whatever the settings say
            blockStart = lang == nullptr ? String::Empty : lang->Lang == Language::Assembly ? "/*" : lang->BlockCommentStart;
            blockEnd = lang == nullptr ? String::Empty : lang->Lang == Language::Assembly ? "*/" : lang->BlockCommentEnd;
        }

        property bool IsPlain { bool get() { return lang == nullptr; } }

        // asked of each identifier that is not a keyword or type: a local, a global, a function of the project
        property IdentifierClass^ Classifier;

        // true when position pos lies inside a /* block comment */, scanning from
        // 'from' (which must not itself be inside a comment, e.g. a line start
        // far enough back) so the cost does not grow with the position in the file
        bool InBlockComment(String^ text, int from, int pos)
        {
            if (lang == nullptr || String::IsNullOrEmpty(blockStart)) return false;
            String^ bs = blockStart; String^ be = blockEnd;
            bool inBlock = false;
            int i = Math::Max(0, from);
            int n = Math::Min(pos, text->Length);
            while (i < n)
            {
                if (inBlock)
                {
                    int e = text->IndexOf(be, i, StringComparison::Ordinal);
                    if (e < 0 || e >= n) return true;
                    i = e + be->Length; inBlock = false; continue;
                }
                wchar_t c = text[i];
                if (c == L'"' || (c == L'\'' && ((!dotIdents && !commentsOnly) || quoted)))   // skip a string literal, as Tokenize does
                {
                    int j = i + 1;
                    while (j < text->Length && text[j] != c && text[j] != L'\n') { if (text[j] == L'\\') j++; j++; }
                    i = j + 1; continue;
                }
                if (AtLineComment(text, i))
                {
                    int e = text->IndexOf(L'\n', i);
                    i = e < 0 ? n : e + 1; continue;
                }
                if (String::CompareOrdinal(text, i, bs, 0, bs->Length) == 0) { inBlock = true; i += bs->Length; continue; }
                i++;
            }
            return inBlock;
        }

        // tokens in text[start, end) ; startInComment = state at 'start'
        List<Token>^ Tokenize(String^ text, int start, int end, bool startInComment)
        {
            List<Token>^ r = gcnew List<Token>();
            if (lang == nullptr) return r;
            if (end > text->Length) end = text->Length;
            String^ bs = blockStart;
            String^ be = blockEnd;
            bool hasBlock = !String::IsNullOrEmpty(bs);
            int i = start;

            if (startInComment && hasBlock)
            {
                int e = text->IndexOf(be, i, StringComparison::Ordinal);
                int stop = e < 0 ? end : Math::Min(end, e + be->Length);
                r->Add(Token(i, stop - i, TokenKind::Comment));
                i = stop;
            }

            bool lineStart = i == 0 || text[i - 1] == L'\n';
            while (i < end)
            {
                wchar_t c = text[i];
                if (c == L'\n') { lineStart = true; i++; continue; }
                if (c == L' ' || c == L'\t' || c == L'\r') { i++; continue; }

                // block comment
                if (hasBlock && String::CompareOrdinal(text, i, bs, 0, bs->Length) == 0)
                {
                    int e = text->IndexOf(be, i + bs->Length, StringComparison::Ordinal);
                    int stop = e < 0 ? end : Math::Min(end, e + be->Length);
                    r->Add(Token(i, stop - i, TokenKind::Comment));
                    i = stop; lineStart = false; continue;
                }
                // line comment
                if (AtLineComment(text, i))
                {
                    int e = text->IndexOf(L'\n', i);
                    int stop = (e < 0 || e > end) ? end : e;
                    r->Add(Token(i, stop - i, TokenKind::Comment));
                    i = stop; continue;
                }
                // preprocessor directive at the start of a line: #include, #define ...
                if (lang->Preprocessor && c == L'#' && lineStart)
                {
                    int j = i + 1;
                    while (j < end && (text[j] == L' ' || text[j] == L'\t')) j++;
                    while (j < end && Char::IsLetter(text[j])) j++;
                    r->Add(Token(i, j - i, TokenKind::Preprocessor));
                    // <file.h> after #include
                    int k = j;
                    while (k < end && text[k] == L' ') k++;
                    if (k < end && text[k] == L'<')
                    {
                        int e = text->IndexOf(L'>', k);
                        int nl = text->IndexOf(L'\n', k);
                        if (e > 0 && (nl < 0 || e < nl) && e < end) { r->Add(Token(k, e - k + 1, TokenKind::String)); j = e + 1; }
                    }
                    i = j; lineStart = false; continue;
                }
                lineStart = false;

                // string / char literal (in a file of comments only, stepped over uncoloured: `"http://x"` is no comment)
                if (c == L'"' || (c == L'\'' && ((!dotIdents && !commentsOnly) || quoted)))
                {
                    int j = i + 1;
                    while (j < end && text[j] != c && text[j] != L'\n') { if (text[j] == L'\\') j++; j++; }
                    if (j < end && text[j] == c) j++;
                    if (j > end) j = end;
                    if (!commentsOnly) r->Add(Token(i, j - i, TokenKind::String));
                    i = j; continue;
                }
                if (commentsOnly) { i++; continue; }
                // number: 42, 0x1F, 3.14f, 1e-3, 10UL
                if (Char::IsDigit(c) || (c == L'.' && i + 1 < end && Char::IsDigit(text[i + 1])))
                {
                    int j = i + 1;
                    while (j < end && (Char::IsLetterOrDigit(text[j]) || text[j] == L'.' ||
                           ((text[j] == L'+' || text[j] == L'-') && (text[j - 1] == L'e' || text[j - 1] == L'E')))) j++;
                    r->Add(Token(i, j - i, TokenKind::Number));
                    i = j; continue;
                }
                // identifier / keyword
                if (Char::IsLetter(c) || c == L'_' || (dotIdents && (c == L'.' || c == L'-')))
                {
                    int j = i + 1;
                    while (j < end && (Char::IsLetterOrDigit(text[j]) || text[j] == L'_' || (dotIdents && text[j] == L'.'))) j++;
                    String^ word = text->Substring(i, j - i);
                    if (keywords->Contains(word)) r->Add(Token(i, j - i, TokenKind::Keyword));
                    else if (types->Contains(word)) r->Add(Token(i, j - i, TokenKind::Type));
                    else if (!dotIdents)
                    {
                        TokenKind known = Classifier != nullptr ? Classifier(word, i) : TokenKind::Plain;
                        if (known != TokenKind::Plain) { r->Add(Token(i, j - i, known)); i = j; continue; }
                        int k = j;
                        while (k < end && (text[k] == L' ' || text[k] == L'\t')) k++;
                        if (k < end && text[k] == L'(') r->Add(Token(i, j - i, TokenKind::Function));
                    }
                    i = j; continue;
                }
                i++;
            }
            return r;
        }

        static Color ColorOf(TokenKind k, Theme^ t)
        {
            switch (k)
            {
            case TokenKind::Keyword:      return t->Keyword;
            case TokenKind::Type:         return t->TypeName;
            case TokenKind::String:       return t->StringLit;
            case TokenKind::Number:       return t->Number;
            case TokenKind::Comment:      return t->Comment;
            case TokenKind::Preprocessor: return t->Preprocessor;
            case TokenKind::Function:     return t->Function;
            case TokenKind::Local:        return t->LocalVar;
            case TokenKind::Global:       return t->GlobalVar;
            default:                      return t->EditorText;
            }
        }

    private:
        // a line comment opens at text[i]: the language's markers (a file of comments only by MarkerAt's rules); in an
        // assembly file TI's `*` in the first column, `//` anywhere, and `#` first on its line or alone between blanks
        // (` # note`; `#1` is an immediate) - common\SymbolScan.h's asmCode, GRIDEm's and Grey's the same
        bool AtLineComment(String^ text, int i)
        {
            if (commentsOnly) return MarkerAt(text, i, lang->LineComment) || MarkerAt(text, i, lineComment2);
            if (lang->Lang == Language::Assembly)
            {
                if (text[i] == L'*' && (i == 0 || text[i - 1] == L'\n')) return true;
                if (String::CompareOrdinal(text, i, "//", 0, 2) == 0) return true;
                if (text[i] == L'#')
                {
                    int k = i;
                    while (k > 0 && (text[k - 1] == L' ' || text[k - 1] == L'\t')) k--;
                    if (k == 0 || text[k - 1] == L'\n') return true;
                    bool after = i + 1 == text->Length || text[i + 1] == L' ' || text[i + 1] == L'\t' ||
                                 text[i + 1] == L'\r' || text[i + 1] == L'\n';
                    if (k < i && after) return true;
                }
            }
            String^ lc = lang->LineComment;
            if (!String::IsNullOrEmpty(lc) && String::CompareOrdinal(text, i, lc, 0, lc->Length) == 0) return true;
            return !String::IsNullOrEmpty(lineComment2) && String::CompareOrdinal(text, i, lineComment2, 0, lineComment2->Length) == 0;
        }

        // common\CommentMarkers.h's lineMarkerAt: `#` only at a line's start or after a blank; with lineFirst only as a
        // command's first word (the line's, or after `&`, `&&`, `||`, `(`; past blanks and `@`), in any case, ended by a blank
        bool MarkerAt(String^ text, int i, String^ marker)
        {
            if (String::IsNullOrEmpty(marker) || i + marker->Length > text->Length) return false;
            if (!lineFirst)
            {
                if (String::CompareOrdinal(text, i, marker, 0, marker->Length) != 0) return false;
                return !String::Equals(marker, "#") || i == 0 || text[i - 1] == L' ' || text[i - 1] == L'\t' || text[i - 1] == L'\n';
            }
            int p = i;
            while (p > 0 && (text[p - 1] == L' ' || text[p - 1] == L'\t' || text[p - 1] == L'@')) p--;
            if (p > 0 && text[p - 1] != L'\n' && text[p - 1] != L'&' && text[p - 1] != L'(' &&
                !(text[p - 1] == L'|' && p > 1 && text[p - 2] == L'|')) return false;
            if (String::Compare(text, i, marker, 0, marker->Length, StringComparison::OrdinalIgnoreCase) != 0) return false;
            int after = i + marker->Length;
            return !Char::IsLetter(marker[marker->Length - 1]) || after == text->Length ||
                   text[after] == L' ' || text[after] == L'\t' || text[after] == L'\r' || text[after] == L'\n';
        }

        LanguageSettings^ lang;
        String^ lineComment2;      // a second line comment: `#` beside `;` in an .ini, `//` greyed in C90
        bool commentsOnly;         // a file of no language: its comments greyed, nothing else
        bool quoted;               // in such a file whose line comment is `#`, a string in single quotes stepped over too
        bool lineFirst;            // in such a file, its line markers only as a command's first word (a batch file's REM)
        String^ blockStart;        // its block comment's markers (Init): the language's, or `/* */` in assembly
        String^ blockEnd;
        HashSet<String^>^ keywords;
        HashSet<String^>^ types;
        bool dotIdents;
    };
}}
