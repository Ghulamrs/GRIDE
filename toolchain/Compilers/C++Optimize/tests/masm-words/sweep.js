// sweep.js - finds every word ml64 refuses as the name of a symbol, and writes MasmReservedWords.inc (cpp11 2.6, c90
// 1.22: the mending plan's WP2.4, item C4 of the full-scale audit of 2026-12-16).
//
//   node sweep.js <ml64.exe> <clang.exe> <out.inc>
//
// The candidates are every word-like token in ml64.exe, in clang.exe (LLVM's x86 instruction table holds every
// mnemonic, which ml64 keeps compressed) and in the tools beside ml64 that hold instruction names of their own
// (msvcdis140.dll, c1.dll, c2.dll, link.exe, dumpbin.exe - those that are there); every condition-code spelling of
// j, set, cmov, loop, rep and fcmov (`jnz`, `setna`: ml64 takes them, and no table spells them out); the register
// families; and MASM's directives and operators as Microsoft documents them (ml64 keeps some - EXTRN, SUBTITLE - out
// of its plain text). Each candidate that could be a C name is written, a few thousand to a file, as `PUBLIC w`,
// `w DD 0` and `lea rax, [w]` in a file with the segments _DATA, _BSS, CONST and _TEXT (A), as `w PROC ... w ENDP`
// and `call w` (B), and as `EXTERN w:PROC` and `call w` (C); a word ml64 refuses in any of them is reserved. A file
// that fails is split until each word stands alone, so a word is named only when it fails by itself.
// The first list (2081 words) had only ml64.exe's and clang.exe's tokens, and missed 229 that ml64 refuses - `jnz`,
// `setz`, `fwait` among them (Fable 5.2's review of WP2.4). The candidates are still a sample, and the list has to
// be right both ways: a word missing from it stops ml64 when a C name is that word, and the compilers can give up
// only words on it - ml64 may give up another word for one it does not know (`OPTION NOKEYWORD:<push_back>` gives
// up PUSH), so a name that is no listed word is never put on an OPTION NOKEYWORD line.
const fs = require("fs"), cp = require("child_process"), os = require("os"), path = require("path");
const [ml64, clang, outFile] = process.argv.slice(2);
if (!outFile) { console.error("usage: node sweep.js <ml64.exe> <clang.exe> <out.inc>"); process.exit(2); }

const DIRECTIVES = `alias align assume byte catstr comm comment db dd df dq dt dw dword echo else elseif elseif1 elseif2 elseifb
 elseifdef elseifdif elseifdifi elseife elseifidn elseifidni elseifnb elseifndef end endif endm endp ends endw equ even
 exitm extern externdef extrn for forc fword goto group if if1 if2 ifb ifdef ifdif ifdifi ife ifidn ifidni ifnb ifndef
 include includelib instr invoke irp irpc label local macro mmword name option org oword page popcontext proc proto
 public purge pushcontext qword real10 real4 real8 record repeat rept sbyte sdword segment sizestr struc struct substr
 subtitle subttl sword tbyte textequ title typedef union while word xmmword ymmword zmmword allocstack code const cref
 data dosseg endprolog err err1 err2 errb errdef errdif errdifi erre erridn erridni errnb errndef errnz exit fardata fpo
 lall lfcond list listall listif listmacro listmacroall model nocref nolist nolistif nolistmacro pushframe pushreg radix
 safeseh sall savereg savexmm128 seq setframe sfcond startup tfcond type xall xcref xlist break continue until untilcxz
 addr and dup eq ge gt high high32 highword imagerel le length lengthof low low32 lowword lroffset lt mask mod ne not
 offset opattr or ptr sectionrel section seg shl short shr size sizeof this width xor basic c fortran pascal stdcall
 syscall vararg near far near16 far16 near32 far32 flat nothing error readonly private export use16 use32 use64 at
 stack common memory para info execute shared nopage nocache discard read write casemap dotname nodotname emulator
 noemulator epilogue prologue expr16 expr32 language ljmp noljmp m510 nom510 nokeyword nosignextend oldmacros
 nooldmacros oldstructs nooldstructs noreadonly scoped noscoped setif2 frame uninit mmx xmm tiny small compact medium
 large huge os_dos os_os2 nearstack farstack carry zero overflow parity sign st spl bpl sil dil`;

function tokens(file, set) {
    const b = fs.readFileSync(file);
    let cur = "";
    for (let i = 0; i <= b.length; i++) {
        const c = b[i];
        if (c !== undefined && ((c >= 48 && c <= 57) || (c >= 65 && c <= 90) || (c >= 97 && c <= 122) || c === 95)) {
            cur += String.fromCharCode(c);
        } else {
            for (const t of [cur, cur.replace(/^[0-9]+/, "")]) {
                const w = t.toLowerCase();
                if (/^[a-z_][a-z0-9_]*$/.test(w) && w.length <= 20) set.add(w);
            }
            cur = "";
        }
    }
}
const cand = new Set(DIRECTIVES.split(/\s+/).filter(Boolean));
tokens(ml64, cand);
tokens(clang, cand);
for (const beside of ["msvcdis140.dll", "c1.dll", "c2.dll", "link.exe", "dumpbin.exe"]) {
    const f = path.join(path.dirname(ml64), beside);
    if (fs.existsSync(f)) tokens(f, cand);
}
const CC = "o no b c nae nb nc ae e z ne nz be na nbe a s ns p pe np po l nge nl ge le ng nle g".split(" ");
for (const p of ["j", "set", "cmov", "loop", "rep", "fcmov"]) for (const c of CC) cand.add(p + c);
for (const p of ["xmm", "ymm", "zmm"]) for (let i = 0; i < 32; i++) cand.add(p + i);
for (let i = 0; i < 16; i++) for (const p of ["cr", "dr", "tr", "st", "mm", "k", "bnd", "tmm"]) cand.add(p + i);
for (let i = 8; i < 16; i++) for (const s of ["", "b", "w", "d", "l"]) cand.add("r" + i + s);
const words = [...cand].sort();
console.error(words.length + " candidates");

const dir = fs.mkdtempSync(path.join(os.tmpdir(), "masm-words-"));
const bad = new Set();
let runs = 0;
function body(mode, list) {
    const L = [["OPTION PROC:PRIVATE", null]];
    if (mode === "A") {
        for (const w of list) L.push(["PUBLIC " + w, w]);
        L.push(["_DATA SEGMENT", null]);
        for (const w of list) L.push([w + " DD 0", w]);
        L.push(["_DATA ENDS", null], ["_BSS SEGMENT", null], ["b$ DD ?", null], ["_BSS ENDS", null]);
        L.push(["CONST SEGMENT", null], ["c$ DD 1", null], ["CONST ENDS", null], ["_TEXT SEGMENT", null], ["f$ PROC", null]);
        for (const w of list) L.push(["  lea rax, [" + w + "]", w]);
        L.push(["  ret", null], ["f$ ENDP", null], ["_TEXT ENDS", null]);
    } else if (mode === "B") {
        L.push(["_TEXT SEGMENT", null]);
        for (const w of list) L.push([w + " PROC", w], ["  ret", w], [w + " ENDP", w]);
        L.push(["f$ PROC", null]);
        for (const w of list) L.push(["  call " + w, w]);
        L.push(["  ret", null], ["f$ ENDP", null], ["_TEXT ENDS", null]);
    } else {
        for (const w of list) L.push(["EXTERN " + w + ":PROC", w]);
        L.push(["_TEXT SEGMENT", null], ["f$ PROC", null]);
        for (const w of list) L.push(["  call " + w, w]);
        L.push(["  ret", null], ["f$ ENDP", null], ["_TEXT ENDS", null]);
    }
    L.push(["END", null]);
    return L;
}
function test(mode, list) {
    const L = body(mode, list), asm = path.join(dir, "s.asm");
    fs.writeFileSync(asm, L.map(x => x[0]).join("\r\n") + "\r\n");
    let out = "";
    runs++;
    try { out = cp.execFileSync(ml64, ["-nologo", "-c", "-Fo", path.join(dir, "s.obj"), asm], { encoding: "utf8", stdio: ["ignore", "pipe", "pipe"] }); }
    catch (e) { out = (e.stdout || "") + (e.stderr || ""); }
    const errs = [...out.matchAll(/s\.asm\((\d+)\) : (?:fatal )?error/g)].map(m => +m[1]);
    if (errs.length === 0 && !/error/i.test(out.replace(/Assembling.*/, ""))) return;
    if (list.length === 1) { bad.add(list[0]); return; }
    const hit = new Set(errs.map(n => (L[n - 1] || [])[1]).filter(Boolean));
    if (errs.length >= 90 || hit.size === 0) {
        const h = list.length >> 1;
        test(mode, list.slice(0, h));
        test(mode, list.slice(h));
        return;
    }
    for (const w of hit) test(mode, [w]);
    const rest = list.filter(w => !hit.has(w));
    if (rest.length) test(mode, rest);
}
for (const mode of ["A", "B", "C"]) {
    for (let i = 0; i < words.length; i += 2000) test(mode, words.slice(i, i + 2000));
    console.error(mode + ": " + bad.size + " reserved so far, " + runs + " runs");
}
fs.rmSync(dir, { recursive: true, force: true });

const list = [...bad].sort();
const lines = [];
let cur = "";
for (const w of list) {
    if ((cur + " " + w).length > 108) { lines.push(cur); cur = w; } else cur = cur ? cur + " " + w : w;
}
lines.push(cur);
const head = [
    "// MasmReservedWords.inc - every word ml64 refuses as the name of a symbol (" + list.length + " words), spelled in lower case:",
    "// the mending plan's WP2.4, item C4 of the full-scale audit of 2026-12-16. Found by asking ml64 14.44.35207 itself:",
    "// each word that ml64.exe, the tools beside it, clang.exe (LLVM's x86 instruction table) or MASM's directive list hold",
    "// was written as `PUBLIC w`, `w DD 0`, `lea rax, [w]`, `w PROC ... w ENDP`, `call w` and `EXTERN w:PROC`, and a word",
    "// ml64 refused in any of them is here - C++Optimize\\tests\\masm-words\\sweep.js does it again for a newer ml64.",
    "// The same file is in Compiler-Ci\\src\\backend and C++Optimize\\src\\backend; keep the two alike.",
    "// The candidates are a sample (see sweep.js). The compilers give up, with OPTION NOKEYWORD, only words listed here.",
];
const text = head.join("\n") + "\n" + lines.map((l, i) => "\"" + l + (i < lines.length - 1 ? " " : "") + "\"").join("\n") + "\n";
fs.writeFileSync(outFile, text.replace(/\n/g, "\r\n"));
console.log(list.length + " reserved words, " + runs + " runs: " + outFile);
