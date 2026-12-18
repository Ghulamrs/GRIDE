// random C program generator: defined behaviour only, valid C90(+long long) and C++ (the full-scale audit of 2026-12-16,
// Fable 5.2; kept by its regression package). node gen.js <seed> writes one program to stdout; a seed always gives the
// same program. Unsigned or guarded arithmetic, guarded division, masked shifts and indexes: any difference between
// two compilers' builds is a fault of one of them.
// Since the audit: a 64-bit integer converted to double goes through L2D, which keeps its low 53 bits - cl /O2 folds
// (long long)(double)x away (C28, cl's fault, not GRIDE's), so a value above 2^53 would differ for cl's reason alone.
// L2D takes no random number, so every seed gives the audit's program but for those conversions.
let seed = parseInt(process.argv[2] || "1"); let s = (seed * 2654435761) >>> 0 || 1;
function rnd(n) { s ^= s << 13; s >>>= 0; s ^= s >>> 17; s ^= s << 5; s >>>= 0; return s % n; }
function pick(a) { return a[rnd(a.length)]; }
const T = [
 { n: "signed char", b: 8, sg: 1 }, { n: "unsigned char", b: 8, sg: 0 }, { n: "short", b: 16, sg: 1 }, { n: "unsigned short", b: 16, sg: 0 },
 { n: "int", b: 32, sg: 1 }, { n: "unsigned", b: 32, sg: 0 }, { n: "long long", b: 64, sg: 1 }, { n: "unsigned long long", b: 64, sg: 0 }, { n: "double", b: 0, sg: 1, fp: 1 } ];
const INT = T[4], UNS = T[5], LL = T[6], ULL = T[7], DBL = T[8];
function rtype(nofp) { let t = T[rnd(nofp ? 8 : 9)]; if (t.fp && rnd(3)) t = T[rnd(8)]; return t; }
function promote(t) { return t.fp ? t : t.b < 32 ? INT : t; }
function common(a, b) { if (a.fp || b.fp) return DBL; a = promote(a); b = promote(b); if (a.b != b.b) return a.b > b.b ? a : b; return (a.sg && b.sg) ? a : (a.b == 32 ? UNS : ULL); }
function uof(t) { return t.b == 64 ? ULL : UNS; }
function konst(t) { if (t.fp) return pick(["0.5", "1.25", "-3.0", "100.0", "0.1", "-7.75", "1e3", "2.0", "0.0"]);
  const r = rnd(10); let v;
  if (r < 4) v = rnd(16); else if (r < 6) v = pick([127, 128, 255, 256, 32767, 32768, 65535, 65536, 2147483647]); else if (r < 8) v = rnd(100000); else v = rnd(0x7fffffff);
  if (t.b == 64 && rnd(3) == 0) return (t.sg ? "" : "") + "0x" + rnd(0x7fffffff).toString(16) + rnd(0x7fffffff).toString(16).padStart(8, "0") + (t.sg ? "LL" : "ULL");
  if (t.b == 64) return v + (t.sg ? "LL" : "ULL");
  if (!t.sg && t.b == 32) return v + "u";
  if (t.sg && rnd(4) == 0) return "(-" + v + ")"; return "" + v; }
let globals = [], arrays = [], fields = [], funcs = [], out = [];
function cast(t, e) { return "((" + t.n + ")(" + e + "))"; }
// returns {e, t}; scope = list of {n,t} readable vars
function expr(d, sc) {
  const r = rnd(d <= 0 ? 4 : 22);
  if (r < 2) { const t = rtype(); return { e: konst(t), t: t.b && t.b < 32 ? INT : t.fp ? DBL : t }; }
  if (r < 4 || d <= 0) { const k = rnd(10);
    if (k < 5 && sc.length) { const v = pick(sc); return { e: v.n, t: v.t }; }
    if (k < 7) { const v = pick(globals); return { e: v.n, t: v.t }; }
    if (k < 9) { const a = pick(arrays); const i = d > 0 ? expr(d - 2, sc) : { e: "" + rnd(8), t: INT }; return { e: a.n + "[" + (i.t.fp ? "D2U(" + i.e + ")" : cast(UNS, i.e)) + " & 7]", t: a.t }; }
    const f = pick(fields); return { e: "gs." + f.n, t: f.t }; }
  if (r < 6) { const t = rtype(); const a = expr(d - 1, sc); if (a.t.fp && !t.fp) return { e: cast(t, (t.b == 64 ? "D2LL(" : "D2I(") + a.e + ")"), t }; if (t.fp && a.t.b == 64) return { e: "L2D(" + a.e + ")", t }; return { e: cast(t, a.e), t }; }
  if (r < 7) { const a = expr(d - 1, sc); const op = pick(["-", "~", "!"]);
    if (op == "!") return { e: "(!" + a.e + ")", t: INT };
    if (a.t.fp) return { e: "(-(" + a.e + "))", t: DBL };
    const p = promote(a.t); if (op == "~") return { e: "(~" + a.e + ")", t: p };
    return p.sg ? { e: cast(p, "-(" + cast(uof(p), a.e) + ")"), t: p } : { e: "(-(" + a.e + "))", t: p }; }
  if (r < 8) { const c = expr(d - 1, sc), a = expr(d - 1, sc), b = expr(d - 1, sc); return { e: "(" + c.e + " ? +" + a.e + " : +" + b.e + ")", t: common(a.t, b.t) }; }
  const a = expr(d - 1, sc), b = expr(d - 1, sc); const ct = common(a.t, b.t);
  if (r < 13) { const op = pick(["+", "-", "*", "+", "-"]);
    if (ct.fp) { if (op == "*") return { e: "FMUL(" + a.e + ", " + b.e + ")", t: DBL }; return { e: "(" + a.e + " " + op + " " + b.e + ")", t: DBL }; }
    if (!ct.sg) return { e: "(" + a.e + " " + op + " " + b.e + ")", t: ct };
    if (a.t.b <= 16 && b.t.b <= 16 && (op != "*" || (a.t.sg && b.t.sg) || (a.t.b == 8 && b.t.b == 8) )) return { e: "(" + a.e + " " + op + " " + b.e + ")", t: ct };
    return { e: cast(ct, cast(uof(ct), a.e) + " " + op + " " + cast(uof(ct), b.e)), t: ct }; }
  if (r < 15) { const op = pick(["/", "%"]);
    if (ct.fp) return { e: "FDIV(" + a.e + ", " + b.e + ")", t: DBL };
    const m = ct.b == 64 ? (ct.sg ? "SLL" : "ULL") : (ct.sg ? "SI" : "UI"); return { e: m + (op == "/" ? "DIV(" : "MOD(") + cast(ct, a.e) + ", " + cast(ct, b.e) + ")", t: ct }; }
  if (r < 17) { const op = pick(["&", "|", "^"]); if (ct.fp) return { e: "(" + a.e + " < " + b.e + ")", t: INT }; return { e: "(" + a.e + " " + op + " " + b.e + ")", t: ct }; }
  if (r < 19) { if (a.t.fp || b.t.fp) return { e: "(" + a.e + " >= " + b.e + ")", t: INT }; const p = promote(a.t); const m = p.b == 64 ? 63 : 31; const sh = "(" + cast(UNS, b.e) + " & " + m + ")";
    if (rnd(2)) return { e: "(" + a.e + " >> " + sh + ")", t: p }; return p.sg ? { e: cast(p, cast(uof(p), a.e) + " << " + sh), t: p } : { e: "(" + a.e + " << " + sh + ")", t: p }; }
  if (r < 21) { const op = pick(["<", ">", "<=", ">=", "==", "!="]); return { e: "(" + a.e + " " + op + " " + b.e + ")", t: INT }; }
  return { e: "(" + a.e + pick([" && ", " || "]) + b.e + ")", t: INT };
}
function conv(t, x) { if (x.t.fp && !t.fp) return cast(t, (t.b == 64 ? "D2LL(" : "D2I(") + x.e + ")"); if (t.fp && x.t.b == 64) return "L2D(" + x.e + ")"; return cast(t, x.e); }
function lvalue(sc) { const k = rnd(10);
  if (k < 4 && sc.length) { const v = pick(sc.filter(v => !v.ro).concat([pick(globals)])); return { e: v.n, t: v.t }; }
  if (k < 6) { const v = pick(globals); return { e: v.n, t: v.t }; }
  if (k < 8) { const a = pick(arrays); return { e: a.n + "[" + rnd(8) + "]", t: a.t }; }
  if (k < 9) { const a = pick(arrays); const v = sc.filter(v => !v.t.fp && v.t.b <= 32); if (v.length) return { e: a.n + "[" + pick(v).n + " & 7]", t: a.t }; return { e: a.n + "[" + rnd(8) + "]", t: a.t }; }
  const f = pick(fields); return { e: "gs." + f.n, t: f.t, bf: f.bf }; }
let lcount = 0;
function stmts(n, d, sc, ind, inloop, fi) { let o = [];
  for (let i = 0; i < n; i++) { const r = rnd(d <= 0 ? 8 : 16);
    if (r < 5) { const l = lvalue(sc); const x = expr(3, sc); o.push(ind + l.e + " = " + conv(l.t, x) + ";"); }
    else if (r < 7) { const l = lvalue(sc); const x = expr(2, sc); if (l.t.fp) { o.push(ind + l.e + " = " + l.e + " + " + conv(DBL, x) + ";"); continue; }
      const op = pick(["+=", "-=", "*=", "&=", "|=", "^=", "<<=", ">>="]);
      if (op == "<<=" || op == ">>=") { if (l.t.sg && op == "<<=") o.push(ind + l.e + " ^= " + conv(l.t, x) + ";"); else o.push(ind + l.e + " " + op + " (" + conv(UNS, x) + " & " + (l.t.b == 64 ? 63 : l.t.b < 32 ? 7 : 31) + ");"); }
      else o.push(ind + l.e + " " + op + " " + conv(l.t.b == 64 ? ULL : UNS, x) + ";"); }
    else if (r < 8) { const l = lvalue(sc); if (l.t.fp || (l.t.sg && l.t.b >= 32)) o.push(ind + l.e + " = " + conv(l.t, expr(1, sc)) + ";"); else o.push(ind + (rnd(2) && !l.bf ? l.e + pick(["++", "--"]) : pick(["++", "--"]) + l.e) + ";"); }
    else if (r < 9 && fi > 0) { const f = funcs[rnd(fi)]; const l = lvalue(sc); o.push(ind + l.e + " = " + cast(l.t, (f.t.fp && !l.t.fp ? (l.t.b == 64 ? "D2LL(" : "D2I(") : "(") + f.n + "(" + f.p.map(p => conv(p.t, expr(2, sc))).join(", ") + "))") + ";"); }
    else if (r < 11) { o.push(ind + "if (" + expr(3, sc).e + ") {"); o = o.concat(stmts(1 + rnd(3), d - 1, sc, ind + "  ", inloop, fi)); if (rnd(2)) { o.push(ind + "} else {"); o = o.concat(stmts(1 + rnd(2), d - 1, sc, ind + "  ", inloop, fi)); } o.push(ind + "}"); }
    else if (r < 13) { const v = "i" + (lcount++); const cnt = 1 + rnd(9); const t = pick([INT, UNS, T[1], T[2], T[3], INT]); const kind = rnd(3);
      o.push(ind + "{ " + t.n + " " + v + ";");
      const sc2 = sc.concat([{ n: v, t, ro: 1 }]);
      if (kind == 0) o.push(ind + "for (" + v + " = 0; " + v + " < " + cnt + "; " + v + "++) {");
      else if (kind == 1) o.push(ind + "for (" + v + " = " + cnt + "; " + v + " > 0; " + v + "--) {");
      else o.push(ind + v + " = 0; do {");
      o = o.concat(stmts(1 + rnd(3), d - 1, sc2, ind + "  ", true, fi));
      if (kind == 2) o.push(ind + "} while (++" + v + " < " + cnt + "); }"); else o.push(ind + "} }"); }
    else if (r < 14) { o.push(ind + "switch (" + conv(UNS, expr(2, sc)) + " & 7) {"); const nc = 2 + rnd(4); let used = {};
      for (let c = 0; c < nc; c++) { const cv = rnd(8); if (used[cv]) continue; used[cv] = 1; o.push(ind + "case " + cv + ":"); o = o.concat(stmts(1 + rnd(2), d - 1, sc, ind + "  ", false, fi)); if (rnd(4)) o.push(ind + "  break;"); }
      if (rnd(2)) { o.push(ind + "default:"); o = o.concat(stmts(1, d - 1, sc, ind + "  ", false, fi)); } o.push(ind + "}"); }
    else if (r < 15 && inloop) { o.push(ind + "if (" + expr(2, sc).e + ") " + pick(["break;", "continue;"])); }
    else { const a = pick(arrays); o.push(ind + "{ " + a.t.n + " *p = &" + a.n + "[" + rnd(7) + "]; *p = " + conv(a.t, expr(2, sc)) + "; p++; *p = " + cast(a.t, "*p ^ " + conv(a.t.fp ? DBL : a.t, expr(1, sc)).replace(/^/, a.t.fp ? "0 * " : "")) .replace("*p ^ 0 * ", "*p + ") + "; }"); }
  }
  return o; }
out.push("#include <stdio.h>");
out.push("#define SIDIV(a, b) ((b) == 0 || ((a) == (-2147483647 - 1) && (b) == -1) ? (a) : (a) / (b))");
out.push("#define SIMOD(a, b) ((b) == 0 || ((a) == (-2147483647 - 1) && (b) == -1) ? (a) : (a) % (b))");
out.push("#define UIDIV(a, b) ((b) == 0 ? (a) : (a) / (b))"); out.push("#define UIMOD(a, b) ((b) == 0 ? (a) : (a) % (b))");
out.push("#define SLLDIV(a, b) ((b) == 0 || ((a) == (-9223372036854775807LL - 1) && (b) == -1) ? (a) : (a) / (b))");
out.push("#define SLLMOD(a, b) ((b) == 0 || ((a) == (-9223372036854775807LL - 1) && (b) == -1) ? (a) : (a) % (b))");
out.push("#define ULLDIV(a, b) ((b) == 0 ? (a) : (a) / (b))"); out.push("#define ULLMOD(a, b) ((b) == 0 ? (a) : (a) % (b))");
out.push("static double fclamp(double d) { return d != d ? 0.0 : d > 1e15 ? 1e15 : d < -1e15 ? -1e15 : d; }");
out.push("#define FMUL(a, b) fclamp((double)(a) * (double)(b))"); out.push("#define FDIV(a, b) ((double)(b) == 0.0 ? (double)(a) : fclamp((double)(a) / (double)(b)))");
out.push("#define L2D(x) ((double)((unsigned long long)(x) & 0x1FFFFFFFFFFFFFULL))");
out.push("#define D2I(d) ((d) > -2e9 && (d) < 2e9 ? (int)(d) : 0)"); out.push("#define D2U(d) ((d) > -1.0 && (d) < 4e9 ? (unsigned)(d) : 0u)"); out.push("#define D2LL(d) ((d) > -9e18 && (d) < 9e18 ? (long long)(d) : 0LL)");
for (let i = 0; i < 6 + rnd(6); i++) { const t = rtype(); globals.push({ n: "g" + i, t }); out.push((rnd(4) ? "" : "static ") + t.n + " g" + i + " = " + cast(t, konst(t)) + ";"); }
for (let i = 0; i < 3; i++) { const t = rtype(); arrays.push({ n: "ar" + i, t }); let v = []; for (let j = 0; j < 8; j++) v.push(cast(t, konst(t))); out.push(t.n + " ar" + i + "[8] = { " + v.join(", ") + " };"); }
{ let fs = []; for (let i = 0; i < 6; i++) { let t = rtype(); const bf = !t.fp && t.b == 32 && rnd(2) ? 1 + rnd(31) : 0; if (bf) t = { n: t.n, b: 32, sg: t.sg, bf }; fields.push({ n: "f" + i, t: bf ? (t.sg ? INT : UNS) : t, bf }); fs.push((t.sg && bf ? "signed " : "") + t.n + " f" + i + (bf ? " : " + bf : "") + ";"); }
  out.push("struct S { " + fs.join(" ") + " } gs;"); }
const nf = 3 + rnd(4);
for (let fi = 0; fi < nf; fi++) { const t = rtype(); const np = rnd(5); let p = []; for (let i = 0; i < np; i++) p.push({ n: "p" + i, t: rtype() });
  let sc = p.slice(); let body = []; const nl = 1 + rnd(4); for (let i = 0; i < nl; i++) { const lt = rtype(); body.push("  " + lt.n + " l" + i + " = " + conv(lt, expr(2, sc)) + ";"); sc.push({ n: "l" + i, t: lt }); }
  body = body.concat(stmts(3 + rnd(6), 3, sc, "  ", false, fi));
  body.push("  return " + conv(t, expr(3, sc)) + ";");
  out.push((rnd(3) ? "static " : "") + t.n + " fn" + fi + "(" + (np ? p.map(x => x.t.n + " " + x.n).join(", ") : "void") + ") {"); out = out.concat(body); out.push("}");
  funcs.push({ n: "fn" + fi, t, p }); }
out.push("static unsigned h = 2166136261u; static void mix(unsigned v) { h = (h ^ v) * 16777619u; }");
out.push("static void mixll(unsigned long long v) { mix((unsigned)v); mix((unsigned)(v >> 32)); }");
out.push("static void mixd(double d) { if (d != d) { mix(77u); return; } if (d > 1e18 || d < -1e18) { mix(d > 0 ? 78u : 79u); return; } mixll((unsigned long long)(long long)d); mixll((unsigned long long)(long long)(d * 1024.0)); }");
function mixof(v) { return v.t.fp ? "mixd(" + v.e + ");" : v.t.b == 64 ? "mixll((unsigned long long)" + v.e + ");" : "mix((unsigned)" + v.e + ");"; }
out.push("int main(void) {"); out.push("  int r, k;");
out.push("  for (r = 0; r < 3; r++) {");
for (const f of funcs) { out.push("    " + mixof({ e: f.n + "(" + f.p.map(p => conv(p.t, { e: rnd(2) ? konst(p.t) : "r * " + (1 + rnd(1000)), t: p.t.fp && 0 ? DBL : INT }).replace("D2I(", "(").replace("D2LL(", "(")).join(", ") + ")", t: f.t })); }
out.push("    printf(\"%08x\\n\", h);"); out.push("  }");
for (const g of globals) out.push("  " + mixof({ e: g.n, t: g.t }));
for (const a of arrays) out.push("  for (k = 0; k < 8; k++) { " + mixof({ e: a.n + "[k]", t: a.t }) + " }");
for (const f of fields) out.push("  " + mixof({ e: "gs." + f.n, t: f.t }));
out.push("  printf(\"%08x\\n\", h);"); out.push("  return 0;"); out.push("}");
console.log(out.join("\n"));
