# Struct alignment: the Microsoft, Linux and TI schemes, and GRIDE's against them

Fable 5.2, 31 December 2026. Asked for before the release that carries Setup 1.10.53's Struct Member Alignment: a study
of how Microsoft's and Linux's compilers lay a structure out, a check of what GRIDE embedded (the `.pro`'s
`"structAlignment"`, the block's `-Zp<n>`, c90 1.40 and cpp11 2.18, the three outlooks), and the mends the study
recommends. Work is on the branch `review/struct-alignment-study`, from `main` at 3ba3180.

**Verdict.** The feature as built does what it says for the ordinary case: with every packing, a struct of scalars,
arrays, nested structs and plain bit-fields was laid out by both compilers exactly as Microsoft's cl lays it out, and on
the C6747 exactly as TI's cl6x does. The study found one fault that gave wrong answers in a running program (the
library's headers followed the program's packing), and eight places where the layout parted from the oracle in less
common code (bit-fields in unions, `alignas` under packing, polymorphic classes under packing, a pragma inside a body,
unnamed bit-fields on the C6747). All nine are mended and tested: c90 is 1.41, cpp11 is 2.19. Six matters are left as
questions, because they change a default, the `.pro`, or more than one outlook (section 7).

## 1. How it was measured

Nothing below is from memory or from a manual alone: each value was printed by the compiler named.

| Oracle | What it stands for | How it was run |
|---|---|---|
| cl 19.44 (Visual Studio 2022), x64 and x86 | Microsoft | built and run, C and C++, with no `/Zp` and `/Zp1` `2` `4` `8` `16` |
| clang 19 from Visual Studio, `--target=x86_64-linux-gnu` and `i686-linux-gnu` | **stands in for GCC** on Linux (System V psABI) | no Linux machine here: the values are read from the constants clang computes (`-emit-llvm`), with `-fpack-struct=<n>` for the packing. Where GCC proper is known to differ from clang it is said, and not measured |
| clang, `--target=arm64-apple-darwin` | GRIDE's third assembly-only target | the same way |
| cl6x 8.2.2 of CCS 7.4, `-mv6740 --abi=eabi` | TI C6000 EABI, **the master oracle** | built, run on GRIDE's `sim6747 --run` |
| cl6x 8.3.13 of CCS 20 | TI, second opinion, and the C++11 part (8.2.2 reads C++03) | the same |

The probe set is 165 struct and union types in C and 67 more in C++: natural layout, bit-fields, bit-fields in
unions, every `#pragma pack` form, a pragma inside a body, `alignas`, empty classes and bases, vptrs and virtual bases
alone and packed, `__declspec(align)` (cl only), `__attribute__((packed, aligned))` (clang only), flexible arrays. For
each type the size, the alignment and every member's offset are printed, and for each bit-field the bits it occupies
(found by storing all ones and reading the bytes). That is 663 values in C and 896 in C++ per compiler and packing.
It is kept in the repository as tests: `toolchain\Compilers\Compiler-Ci\tests\cases\abi41.*` and
`toolchain\Compilers\C++Optimize\tests\struct-alignment\abi*`.

The two cl6x versions gave the same 663 C values. One case was not run: cl x86 in C++ with the last 16 polymorphic
types, at no `/Zp`, `/Zp8` and `/Zp16` - the security software refused to start those three freshly built programs, and
it was not worked around. Their values in section 3 come from the run before those types were added (the `-` cells).
GRIDE has no 32-bit x86 back end, so nothing of GRIDE's rests on them.

## 2. The three schemes

### 2.1 Microsoft (cl, x64 and x86)

- **Natural layout.** Each member goes at the next multiple of its alignment; the struct's alignment is its widest
  member's, and its size is rounded up to it. A scalar's alignment is its size, on x86 too: `double` and `long long` are
  8-aligned inside a struct in 32-bit code (`{ char c; double d; short s; int i; }` is 24 bytes on both). `long` is 4
  bytes, `long double` is `double`, a pointer 8 (x64) or 4 (x86), `wchar_t` 2.
- **`/Zp<n>` and `#pragma pack(n)`**, n = 1, 2, 4, 8, 16: no member is aligned beyond n. `/Zp` sets the value a file
  starts with; `pack()` returns to it. The default is **16 on x64 and 8 on x86** (`#pragma pack(show)` says so), which
  lays ordinary structs out as 8 does - they differ only where something has an alignment of 16 (one measured case,
  finding 11). Forms: `pack(n)`, `pack()`, `pack(push)`, `pack(push, n)`, `pack(push, id)`, `pack(push, id, n)`,
  `pack(pop)`, `pack(pop, id)`, `pack(pop, n)` (pops, then sets n), `pack(show)` (warning C4810). A value that is not
  1, 2, 4, 8 or 16 is warned (C4086) and ignored; a pop with nothing pushed is warned (C4161).
- **The packing is taken per member, where the member is declared**, not once for the struct: a pragma inside a body
  changes the members after it. The size is rounded by the packing in force at the closing brace.
  `{ char c; int i; <pack(1)> char e; double d; }` is 17 bytes aligned 4: i at 4, e at 8, d at 9.
- **Required alignment.** `alignas(N)` and `__declspec(align(N))` ask for an alignment, and packing does not lower
  what was asked for. It travels with the type: a member whose class is `alignas(16)`, or holds such a member or base,
  keeps 16 under `pack(1)` (`{ char c; X1 x; char e; }` with `struct alignas(16) X1` is 48 bytes aligned 16 with every
  packing). `alignas` smaller than the type's own alignment is an error in C++; `__declspec(align(4))` on a struct of a
  `double` under `pack(1)` gives 12 bytes aligned 4.
- **Bit-fields.** A bit-field lives in a unit of its declared type. A following bit-field shares the unit only if its
  type has the same size and it fits; otherwise a new unit starts, aligned as that type. So
  `{ char a : 4; int b : 4; char c : 4; char z; }` is 12 bytes (4 on Linux). Packing aligns the units, it never lets a
  field straddle: `{ char c; unsigned b : 30; char e; }` under `pack(1)` is 6 bytes with b in bytes 1 to 4. A
  zero-width bit-field is ignored unless it follows a bit-field; then it closes the unit and aligns the struct to its
  type. An unnamed bit-field of a width behaves as a named one.
- **Bit-fields in a union** (not documented; measured): the field takes its whole unit for the union's size and gives
  the union no alignment. `union { int a : 3; char c; }` is 4 bytes aligned 1; `union { short a : 3; char c[3]; }` is 3
  bytes; `{ char c; union { int a : 3; char c; } u; char e; }` is 6 bytes with u at 1.
- **Classes.** A vfptr goes first and pushes the members back by the pointer's size rounded up to the class's
  alignment (`{ virtual void f(); alignas(16) char c; }`: c at 16, 32 bytes). A vbptr follows the vfptr; virtual bases
  come after the non-virtual part, which is first rounded up to its (packed) alignment. The vfptr and vbptr are aligned
  by the packing like members: `{ virtual void f(); char c; }` under `pack(1)` is 9 bytes. An empty class is 1 byte;
  an empty base takes none; a derived class's members start after the base's full size (tail padding is not reused).
- **Flexible array member** `T data[]` last: adds no size, aligns the struct. An empty struct is an error in C, 1 byte
  in C++.

### 2.2 Linux (GCC, System V psABI; measured with clang)

- **x86-64**: as above for scalars, except `long` is 8 and `long double` is 16 bytes aligned 16 (`{ char c; long double
  ld; char e; }` is 48 bytes; 24 with cl). `wchar_t` is 4.
- **i386**: `double`, `long long` and `long double` (12 bytes) are aligned **4** inside a struct, so
  `{ char c; double d; short s; int i; }` is 20 bytes aligned 4 where every other target here has 24 aligned 8. A
  struct exchanged between 32-bit Linux and anything else needs explicit padding or packing.
- **Bit-fields** are packed into the bytes that follow the previous member whatever their types, as long as the field
  does not cross a boundary of its own type's size: `{ char a : 4; int b : 4; char c : 4; char z; }` is 4 bytes. The
  declared type still gives the struct its alignment when the field is named. A zero-width field aligns the next
  member to its type and does not align the struct; an unnamed field of a width does not align the struct either
  (`{ char c; unsigned : 3; char d; }` is 3 bytes aligned 1). In a union a bit-field is a member like any other
  (`union { int a : 3; char c; }` is 4 aligned 4).
- **`__attribute__((packed))`** on a struct aligns every member 1 (a nested struct keeps its inner layout); on a
  member, that member only. **`__attribute__((aligned(N)))`** raises; on a member it can also lower when combined with
  `packed`. Through a typedef it can lower a type's alignment (`typedef int i2 __attribute__((aligned(2)))`).
- **`#pragma pack`** is taken with Microsoft's syntax but GNU meaning: it caps the alignment of every member, **also
  one that `alignas` asked more for** (`{ char c; alignas(8) int i; char e; }` under `pack(1)` is 6 bytes; 16 with cl),
  and **bit-fields then straddle** (`{ char c; unsigned b : 30; char e; }` under `pack(2)` is 6 bytes; 8 with cl).
  clang takes the packing in force at the struct's head for the whole struct; GCC proper is reported to take the one
  at the closing brace - not measured. `-fpack-struct[=n]` is the command-line form; unlike `/Zp` it changes the ABI
  of every header the file reads, and GCC's manual warns against it for that reason.
- **Classes** (Itanium C++ ABI): the vptr is first; a derived class's members may reuse a non-POD base's tail padding
  (`struct X9 : XNB { char d; }` is 8 bytes; 12 with cl); virtual bases follow the non-virtual part without rounding.

### 2.3 TI C6000 EABI (cl6x, `-mv6740 --abi=eabi`)

- **Natural layout**: `long` 4, `long long` and `double` and `long double` 8 aligned 8, pointer 4, `wchar_t` 2. Structs
  of scalars come out as cl x64 with 4-byte pointers and `long`.
- **Bit-fields** follow the Linux rule (packed after the previous member, not crossing the declared type's size), with
  one difference: **every unnamed bit-field aligns the struct to its type, a zero-width one too**.
  `{ char a; int : 0; char b; }` is 8 bytes aligned 4 (5 aligned 1 on Linux, 2 aligned 1 with cl);
  `{ int : 0; char b; }` is 4 aligned 4.
- **Packing**: cl6x **does** read `#pragma pack` and `__attribute__((packed))`, with the GNU meaning (bit-fields
  straddle, the packing at the head), and reads a packed member byte by byte or with its unaligned loads. A union's own
  alignment is not lowered (`union { char c[5]; double d; }` under `pack(1)` is 8 aligned 8), nor is `alignas`.
- **Why GRIDE refuses a packing below 8 there**: not because TI does. GRIDE's C6747 back end emits aligned loads and
  stores only (`LDW`, `LDDW`, not `LDNW`, `LDNDW`), so a member at an odd address would be read wrongly. Refusing is the
  honest answer until the back end can read one (question 4 of section 7). 8 and 16 change nothing on the C6747, whose
  widest scalar is 8.

## 3. Measured

Size/alignment in bytes. `c90` and `cpp11` are GRIDE's after the mends, on Windows x64; the last column is c90 on the
C6747. A cell in **bold** is where GRIDE differed before the mends (the old value is in section 4).

### 3.1 Natural layout

| | type | cl x64 | cl x86 | Linux x86-64 | Linux i386 | cl6x | c90 | cpp11 | c90 C6747 |
|---|---|---|---|---|---|---|---|---|---|
| N1 | `{ char c; double d; short s; int i; }` | 24/8 | 24/8 | 24/8 | 20/4 | 24/8 | 24/8 | 24/8 | 24/8 |
| N3 | `{ char a; long l; char b; }` | 12/4 | 12/4 | 24/8 | 12/4 | 12/4 | 12/4 | 12/4 | 12/4 |
| N4 | `{ char c; long double ld; char e; }` | 24/8 | 24/8 | 48/16 | 20/4 | 24/8 | 24/8 | 24/8 | 24/8 |
| N5 | `{ char c; void *p; char d; }` | 24/8 | 12/4 | 24/8 | 12/4 | 12/4 | 24/8 | 24/8 | 12/4 |
| N7 | `{ char c; N1 n; char d; }` | 40/8 | 40/8 | 40/8 | 28/4 | 40/8 | 40/8 | 40/8 | 40/8 |
| N9 | `{ char c; union { char c[9]; double d; int i; } u; char d; }` | 32/8 | 32/8 | 32/8 | 20/4 | 32/8 | 32/8 | 32/8 | 32/8 |
| N11 | `{ char c; long long ll; char d; }` | 24/8 | 24/8 | 24/8 | 16/4 | 24/8 | - | 24/8 | - |
| N13 | `{ double d; char c; }` | 16/8 | 16/8 | 16/8 | 12/4 | 16/8 | 16/8 | 16/8 | 16/8 |
| N18 | `{ char c; short m[2][3]; double d[2]; }` | 32/8 | 32/8 | 32/8 | 32/4 | 32/8 | 32/8 | 32/8 | 32/8 |

c90 has no `long long` (the `-` cells). All 19 natural types agree with the oracle of each target.

### 3.2 Bit-fields

| | type | cl x64 | Linux x86-64 | cl6x | c90 | cpp11 | c90 C6747 |
|---|---|---|---|---|---|---|---|
| B1 | `{ unsigned a : 3, b : 5, c : 26; char z; }` | 12/4 | 12/4 | 12/4 | 12/4 | 12/4 | 12/4 |
| B2 | `{ char c; unsigned a : 6, b : 6; int i; }` | 12/4 | 8/4 | 8/4 | 12/4 | 12/4 | 8/4 |
| B3 | `{ char a : 4; int b : 4; char c : 4; char z; }` | 12/4 | 4/4 | 4/4 | 12/4 | 12/4 | 4/4 |
| B4 | `{ char a; int : 0; char b; }` | 2/1 | 5/1 | 8/4 | 2/1 | 2/1 | **8/4** |
| B8 | `{ int a : 31; int b : 2; char z; }` | 12/4 | 8/4 | 8/4 | 12/4 | 12/4 | 8/4 |
| B11 | `{ long long a : 4; int b : 4; char z; }` | 16/8 | 8/8 | 8/8 | - | 16/8 | - |
| B13 | `{ unsigned short a : 9, b : 9; unsigned char c : 3; char z; }` | 6/2 | 6/2 | 6/2 | 6/2 | 6/2 | 6/2 |
| B15 | `union { int a : 3; char c; }` | 4/1 | 4/4 | 4/4 | **4/1** | **4/1** | 4/4 |
| B17 | `{ char a; short : 0; char b; }` | 2/1 | 3/1 | 4/2 | 2/1 | 2/1 | **4/2** |
| B18 | `{ char a : 1; int : 0; char b; }` | 8/4 | 5/1 | 8/4 | **8/4** | 8/4 | **8/4** |
| B20 | `{ int : 0; char b; }` | 1/1 | 1/1 | 4/4 | 1/1 | 1/1 | **4/4** |
| B21 | `{ char c; unsigned : 3; char d; }` | 12/4 | 3/1 | 4/4 | 12/4 | 12/4 | 4/4 |
| B23 | `{ unsigned a : 1; unsigned short b : 1; unsigned c : 1; char z; }` | 16/4 | 4/4 | 4/4 | 16/4 | 16/4 | 4/4 |
| BU4 | `union { short a : 3; char c[3]; }` | 3/1 | 4/2 | 4/2 | **3/1** | **3/1** | 4/2 |
| BU5 | `{ char c; B15 u; char e; }` | 6/1 | 12/4 | 12/4 | **6/1** | **6/1** | 12/4 |
| BU7 | `union { char c[7]; int a : 3; }` | 7/1 | 8/4 | 8/4 | **7/1** | **7/1** | 8/4 |
| BU8 | `union { char a : 3; int : 0; }` | 4/1 | 1/1 | 4/4 | **4/1** | **4/1** | 4/4 |

cl x86 gives cl x64's values and Linux i386 Linux x86-64's on every row but B11 (4/4 on i386). The bits each of the 91
bit-fields occupies were compared too, and GRIDE's agree with its target's oracle (the first field in the lowest bits on all).

### 3.3 Packing

`A` is `{ char c; double d; short s; int i; }`; `_n` is under `#pragma pack(n)`. With `/Zp<n>` or `-Zp<n>` in place of
the pragma the same values came out. cl6x is given for comparison: GRIDE refuses these on the C6747.

| | type | cl x64 | cl x86 | Linux x86-64 | Linux i386 | cl6x | c90 | cpp11 |
|---|---|---|---|---|---|---|---|---|
| A_1 | A | 15/1 | 15/1 | 15/1 | 15/1 | 15/1 | 15/1 | 15/1 |
| A_2 | A | 16/2 | 16/2 | 16/2 | 16/2 | 16/2 | 16/2 | 16/2 |
| A_4 | A | 20/4 | 20/4 | 20/4 | 20/4 | 20/4 | 20/4 | 20/4 |
| A_8, A_16 | A | 24/8 | 24/8 | 24/8 | 20/4 | 24/8 | 24/8 | 24/8 |
| C_1 | `{ char c; N1 n; char e; }`, N1 not packed | 26/1 | 26/1 | 26/1 | 22/1 | 26/1 | 26/1 | 26/1 |
| E_2 | `{ char c; unsigned b : 30; char e; }` | 8/2 | 8/2 | 6/2 | 6/2 | 6/2 | 8/2 | 8/2 |
| F_1 | `{ char c; short b : 4; int d : 4; char e; }` | 8/1 | 8/1 | 3/1 | 3/1 | 3/1 | 8/1 | 8/1 |
| T_1 | `{ unsigned a : 3; char c; unsigned b : 3; char e; }` | 10/1 | 10/1 | 4/1 | 4/1 | 4/1 | 10/1 | 10/1 |
| U_1 | `union { char c[5]; double d; }` | 8/1 | 8/1 | 8/1 | 8/1 | 8/8 | 8/1 | 8/1 |
| R8 | `{ char c; <pack(1)> int i; double d; }` | 13/1 | 13/1 | 16/8 | 16/4 | 16/8 | **13/1** | **13/1** |
| R9 | under pack(1): `{ char c; <pack()> int i; double d; }` | 16/8 | 16/8 | 13/1 | 13/1 | 13/1 | **16/8** | **16/8** |
| R11 | `{ char c; int i; <pack(1)> char e; double d; }` | 17/4 | 17/4 | 24/8 | 20/4 | 24/8 | **17/4** | **17/4** |
| BV2 | pack(1): `union { int a : 3; char c; }` | 4/1 | 4/1 | 1/1 | 1/1 | 4/4 | **4/1** | **4/1** |
| BX7 | pack(2): `union { char c[7]; int a : 3; }` | 7/1 | 7/1 | 8/2 | 8/2 | 8/4 | **7/1** | **7/1** |

The push and pop forms (R1 to R7: `push`, `push, n`, `push, id, n`, `pop`, `pop, id`, a `pack()` inside a push, a pop
to the bottom under each `/Zp`) agreed with cl before the study and still do.

### 3.4 C++

| | type | cl x64 | Linux x86-64 | cl6x 8.3.13 | cpp11 |
|---|---|---|---|---|---|
| X3 | `{ char c; X1 x; char d; }`, `struct alignas(16) X1 { char c; }` | 48/16 | 48/16 | 48/16 | 48/16 |
| X9 | `struct X9 : XNB { char d; }`, XNB `{ XNB(); int i; char c; }` | 12/4 | 8/4 | 8/4 | 12/4 |
| X10 | `{ virtual void f(); char c; }` | 16/8 | 16/8 | 8/4 | 16/8 |
| X22 | `{ char c; alignas(32) int i; }` | 64/32 | 64/32 | 64/32 | 64/32 |
| V1 | `{ virtual void f(); alignas(16) char c; }` | 32/16, c at 16 | 32/16, c at 16 | 32/16 | **32/16, c at 16** |
| V10 | `struct V10 : virtual XB { virtual void f(); char d; }` | 32/8 | 24/8 | 16/4 | 32/8 |
| V11 | `struct V11 : virtual XB { alignas(16) char d; }` | 48/16 | 32/16 | 32/16 | 48/16 |
| Y1 | pack(1): `{ char c; alignas(8) int i; char e; }` | 16/8 | 6/1 | 16/8 | 16/8 |
| Y2 | pack(1): `{ char c; X1 x; char e; }` | 48/16 | 18/1 | 18/1 | **48/16** |
| Y3 | pack(1): `{ virtual void f(); char c; double d; }` | 17/1 | 17/1 | 13/1 | **17/1** |
| Y6 | pack(1): `{ char c; Y5 y; char e; }`, `struct alignas(8) Y5` | 24/8 | 10/1 | 10/1 | **24/8** |
| V2_1 | pack(1): `{ virtual void f(); char c; }` | 9/1 | 9/1 | 5/1 | **9/1** |
| V9_1 | pack(1): `struct : virtual XB { virtual void f(); char d; double e; }` | 33/1 | 25/1 | 21/1 | **33/1** |
| V8_1 | pack(1): `{ virtual void f(); alignas(16) char c; }` | 32/16 | 9/1 | 32/16 | **32/16** |

cpp11 on Windows now gives cl's value for all 862 values with each of no `/Zp`, 1, 2, 4, 8 and 16. cpp11's layouts for
the C6747, x86_64-linux and arm64-darwin with nothing packed give their oracle's for all 283 values each.

### 3.5 Other forms

- `__declspec(align(N))` (cl): on a type or a member, never lowered by packing; a member of such a type under `pack(1)`
  keeps it (96 bytes aligned 32 for `{ char c; M2 m; char e; }` with `__declspec(align(32)) M2`).
- `__attribute__((packed))` (clang for Linux): `{ char c; double d; short s; int i; }` 15/1; on one member
  `{ char c; int i packed; double d; }` 16/8 with i at 1; `packed, aligned(4)` on a struct 12/4;
  `aligned(2)` through a typedef of `int` lowers it: `{ char c; i2 i; }` is 6/2.
- Flexible array `{ int n; char data[]; }`: 4/4 on all; `{ char c; double d[]; }`: 8/8, and 1/1 under `/Zp1`.

## 4. Findings

Severity: **high** - a correct program gives wrong answers; **medium** - a layout that differs from the platform's in
code a user can reasonably write, so that data exchanged with code built by the platform's compiler, a file or a device
is misread; **low** - the same in rare code, or a refusal that was not needed; **note** - intended, or outside the
shipped paths.

| # | Severity | Finding | Mended |
|---|---|---|---|
| 1 | high | The library's and system's headers follow the program's packing | 17b320b |
| 2 | medium | Microsoft: a bit-field in a union (c90, cpp11) | c1f268b, 61716c3 |
| 3 | medium | Microsoft: packing lowered an alignment that `alignas` asked for through a type (cpp11) | 61716c3 |
| 4 | medium | Microsoft: a vptr with an `alignas(16)` member; vptr and vbptr not packed (cpp11) | 61716c3 |
| 5 | medium | C6747: unnamed and zero-width bit-fields did not align the struct (c90, cpp11) | c1f268b, 61716c3 |
| 6 | low | Microsoft: `#pragma pack` inside a struct's body read at the head (c90, cpp11) | c1f268b, 61716c3 |
| 7 | low | Microsoft: a zero-width bit-field after a bit-field did not align the struct (c90) | c1f268b |
| 8 | low | C6747: `#pragma pack(8)`, `(16)`, `()` refused though they pack nothing (c90, cpp11) | 9d1af4c, 61716c3 |
| 9 | low | x86_64-linux, arm64-darwin: an unnamed bit-field aligned the struct (c90, cpp11) | c1f268b, 61716c3 |
| 10 | note | x86_64-linux, arm64-darwin: `#pragma pack` and `-Zp` follow Microsoft's rules, not GNU's | left, question 5 |
| 11 | note | "8 is the default" - cl's default on x64 is 16 | left, no change needed |
| 12 | low | The block and the outlooks read the `.pro`'s value differently in three places | left, questions 1 to 3 |
| 13 | note | The C6747 refuses a packing below 8, where cl6x packs | left, question 4 |
| 14 | note | Spellings not read: `__declspec(align)`, `__attribute__`; cl's lenient pragma forms are errors | left, intended |
| 15 | note | The header-only C++ library under `-Zp` | left, question 6 |

### 1. The headers follow the program's packing (high)

No header of GRIDE's set its own packing. A project with `"structAlignment": 1` is compiled with `-Zp1`, the headers it
includes with it, so `struct stat`, `FILE`'s relatives, `SECURITY_ATTRIBUTES` and the rest were laid out packed in the
program while the run-time library and Windows, which fill them, use the natural layout.

Evidence, c90 1.40 with `-Zp1`: `sizeof(struct stat)` 46 with `st_size` at 18 (48 and 20 without); `stat()` of a
10-byte file reported 655360 bytes; `SECURITY_ATTRIBUTES` 16 bytes for Windows's 24. The same holds for a program that
includes a header after its own `#pragma pack(1)` and forgets the `pack()`. Microsoft's headers guard against both
with `#pragma pack(push, _CRT_PACKING)` (8) ... `#pragma pack(pop)`; Linux's do not need to, since `-fpack-struct` is
not a project setting there.

Mend (17b320b): each header that declares a struct, union or class the library or the system shares now reads it under
`#pragma pack(push, 8)` ... `#pragma pack(pop)`: `toolchain\include\c\` `fenv.h` `inttypes.h` `locale.h` `stdarg.h`
`stddef.h` `stdio.h` `stdlib.h` `time.h` `wchar.h` `sys\stat.h`; `toolchain\include\win\` `io.h` `windows.h`; cpp11's
`<exception>` `<new>` `<typeinfo>` (the three the compiled C++ run-time shares with a program - the rest of the C++
library is in headers only, finding 15). Tests: c90 `cases\packhdr41.c` (calls `stat()`), cpp11
`tests\struct-alignment\headers.cpp`, each with no `-Zp`, `-Zp1`, `-Zp2`, `-Zp4` and the headers included under
`#pragma pack(1)`.

### 2. Microsoft: a bit-field in a union (medium)

`toolchain\Compilers\Compiler-Ci\src\Parser.cpp` and `C++Optimize\src\parser\ParserType.cpp`,
`structOrUnionSpecifier`. Both gave a union's bit-field the alignment of its type and only the bits it used:
`union { int a : 3; char c; }` was 4 bytes aligned 4 (cl: aligned 1), a struct holding it between two chars 12 bytes
(cl: 6). Under `pack(1)` the same union was **1 byte**, while the code that stores `a` writes a 32-bit unit: three
bytes past the union. Now the field takes its whole unit and aligns nothing, as cl; a zero-width field that follows
one does the same (BU8). Probe rows B15 and, of BU1 to BU9, BV2 to BV7, BX2 and BX7, those with a union.

### 3. Microsoft: `alignas` through a type, under packing (medium, cpp11)

cpp11 2.18 kept `alignas` written on a member under packing (Y1 was right) but not the alignment a member's type had
been given: `{ char c; X1 x; char e; }` with `struct alignas(16) X1` under `pack(1)` was 18 bytes aligned 1 with x at 1
(cl: 48 aligned 16, x at 16). With `-Zp8` - not a switch the block gives, but one the compiler takes - X3 of section
3.4 was 32 bytes for cl's 48. An object of an over-aligned type could so lie at an address its type forbids. Now a
type records the alignment that was asked for (`Type::requiredAlign`, through members, bases and arrays), and packing
does not go below it. Rows X3 under each `-Zp`, Y2, Y6, Y9.

### 4. Microsoft: polymorphic classes (medium, cpp11)

Two faults. With **no packing at all**, `{ virtual void f(); alignas(16) char c; }` had c at 8, an address its
alignment forbids (cl: 16) - the members were pushed back by the pointer's 8 bytes, not by 8 rounded up to the class's
alignment. And under packing the vfptr and the vbptr kept their 8-byte alignment: `{ virtual void f(); char c; }` under
`pack(1)` was 16 bytes (cl: 9), a class with a virtual base likewise (V3_1, V9_1, V13_1), and the non-virtual part was
rounded by the unpacked alignment before the virtual bases (V11 under `-Zp1`). Rows V1, V7, Y3, V2_n to V13_n.

### 5. C6747: unnamed bit-fields (medium)

On the C6747 both compilers used the Linux rule (an unnamed bit-field aligns nothing). cl6x aligns the struct to the
type of every unnamed bit-field, the zero-width one included: `{ char a; int : 0; char b; }` is 8 bytes aligned 4,
GRIDE had 5 aligned 1; rows B4, B17, B18, B20, B27. This is the one place where a struct shared with TI-built code
(a CCS project's library, a DSP/BIOS header with reserved fields written as `int : 0`) had a different size. Now a
target says which it is (`Target::unnamedBitFieldsAlign`, true for the C6747).

### 6. `#pragma pack` inside a body (low)

Both compilers read the packing once, at the struct's head (as clang and cl6x do). cl reads it at each member and
rounds the size by the one at the closing brace; rows R8 to R12. Rare in written code, but it is what a header does
that changes the packing between two members of a large struct. Mended to cl's rule for the Windows target, which is
the only one where a packing below 8 is taken.

### 7. Microsoft: zero-width bit-field after a bit-field (low, c90)

`{ char a : 1; int : 0; char b; }`: cl 8 bytes aligned 4, c90 5 aligned 1 (cpp11 had it right). Row B18.

### 8. C6747: harmless pragmas refused (low)

`#pragma pack(8)`, `pack(16)`, `pack()` and a push or pop leaving one of them were refused on the C6747 although
`-Zp8` and `-Zp16` were taken. Needed for finding 1's guards to be readable there. Below 8 the refusal stands, in the
same words. Tests: c90 `cases\pack41c6x.c`, `pack41c6xbad.c`; cpp11 `c6x-pack8.cpp`.

### 9. Linux and Darwin: an unnamed bit-field (low)

`{ char c; unsigned : 3; char d; }`: clang 3 bytes aligned 1 on both, GRIDE 4 aligned 4. These targets reach assembly
only (`-S`), so nothing shipped depended on it; mended with the same hook as finding 5.

### 10. Linux and Darwin: packing follows Microsoft's rules (note, left)

On x86_64-linux and arm64-darwin a `#pragma pack` or `-Zp` is applied as on Windows: bit-fields do not straddle
(E_2: GRIDE 8, clang 6), `alignas` survives the packing (Y1: 16, clang 6), the pragma is read per member. Left: the two
targets are not shipped as back ends that link, and making them GNU-exact means a second set of rules in both parsers.
Question 5.

### 11. "8 is the default" (note, left)

The feature's wording (Help, the outlooks' comments, the compilers' `--help`: "none -Zp8") takes 8 for Microsoft's
default. On x64 cl's default is 16. For every probe but one the two are the same layout; the one is a class with a
virtual base and an `alignas(16)` member (V11: 48 bytes by default and with `/Zp16`, 32 with `/Zp8`). What GRIDE does
is right: for `"structAlignment": 8` the block gives no switch, and c90 and cpp11 with no switch give cl's default
layout (862 of 862 values); with `-Zp8` they give cl's `/Zp8` layout. So GRIDE's "8" is in fact cl's default. A Visual
Studio project that says `8Bytes` explicitly is built as the default, which differs from Visual Studio in that one
case only. No change recommended; the wording could say "cl's default" at the next edit of those texts.

### 12. The block and the outlooks differ in three places (low, left)

The block is `common\compile\src\project.cpp` (`readStructAlignment`, line 220) and `plan.cpp`
(`Planner::structAlignment`, line 604); the outlooks read the key in `GRIDEd\GRIDE\src\Model\GrideProject.h` line 355,
`GRIDE 2.0\src\Project\GrideProject.h` line 220 and `GRIDE 1.0\src\project.cpp` line 1044.

- **A number written as a string.** `"structAlignment": "4"` is 4 to the three outlooks and a plan error to the block
  ("is "4", which is none of 1, 2, 4, 8 and 16"). So Project Properties shows 4 and the build refuses.
- **A value that is none of the five** (3, true, 32). The block refuses to plan and names the value. The outlooks keep
  it as written and show 8; on the paths where an outlook plans a build itself they build with 8 and say nothing.
- **A configuration's own value.** The block honours `"configurations": { "Debug|Windows": { "structAlignment": 2 } }`
  and the `buildConfigurations` form (measured through gride-plan: Debug `-Zp2`, Release `-Zp16`, project 4 for the
  rest). The outlooks read, show and write the project's value only, so a configuration's value is built with but
  never seen, and Project Properties shows a number the build does not use.

All three are consistent within the block and tested there (`common\compile\tests\tests.cpp`, 1128 checks). They are
left because each asks for a decision that changes the `.pro` or the three outlooks together; questions 1 to 3.

Measured on the block and correct: 4 gives `-Zp4` on every c90 and cpp11 step; `4.0` is 4; `"Default"` and 8 give no
switch; 16 gives `-Zp16`, on the C6747 too; 1, 2, 4 for the C6747 give "structAlignment 2 is not supported for the
C6747: its loads are aligned only" and nothing is built; a project built with 1 that uses iostream, containers, files
and exceptions ran with the same output as with 8 (apart from its own `sizeof`).

### 13. The C6747 refuses where cl6x packs (note, left)

Section 2.3. A CCS project whose source says `#pragma pack(1)` or `__attribute__((packed))` builds with TI's tools and
is refused by GRIDE's, with a message that says why. That is a limit of the back end, not a layout fault. Question 4.

### 14. Spellings and strictness (note, intended)

- cpp11 reads `alignas` and `alignof` only: `__declspec(align(N))` and `__attribute__((packed))`,
  `__attribute__((aligned(N)))` are syntax errors, not silently ignored. c90, being C90, has no alignment specifier.
- Where cl warns and goes on - `pack(3)`, `pack(0)`, `pack(32)`, `pack(pop, 4)` - GRIDE's compilers stop with an error
  (tests `pack40bad*`). `pack(show)` is accepted and prints nothing. A pop with nothing pushed does nothing, as cl
  after its warning.
- cpp11 refuses a flexible array member, and on the C6747 an `alignas(16)` local variable ("not supported yet"), both
  with a message.

### 15. The header-only C++ library under `-Zp` (note, left)

`std::string` is 48 bytes with no packing and 41 with `-Zp1`; `std::ios_base` 432 and 424. Inside one project that is
harmless: every file is compiled with the project's value, and the compiled C++ run-time shares only the three headers
that finding 1 now guards. It matters when two projects with different values exchange such an object - a static
library built with 8 and a program built with 1 that passes it a `std::string`. Microsoft guards its whole library for
this reason. Question 6.

## 5. Recommendations and what was done

| Recommendation | Done |
|---|---|
| Guard the shared headers with `pack(push, 8)` | 17b320b, with tests |
| Lay bit-fields of unions out as cl | c1f268b (c90 1.41), 61716c3 (cpp11 2.19) |
| Keep an alignment that was asked for under packing | 61716c3 |
| Pack the vptr and vbptr; place members after the vptr by the class's alignment | 61716c3 |
| Align a struct by its unnamed bit-fields on the C6747 | c1f268b, 61716c3 |
| Read the packing per member and round by the closing brace's | c1f268b, 61716c3 |
| Take `pack(8)`, `(16)`, `()` on the C6747 | 9d1af4c, 61716c3 |
| Keep the probe set as tests of both compilers | in c1f268b and 61716c3 |
| Versions | c90 1.41, cpp11 2.19 in `Driver.cpp`, `Version.h`; `MANIFEST.md` and `toolchain.json` 313482f. compile stays 1.28: the block was not touched |
| Bring the block and the outlooks to one reading of the `.pro` | questions 1 and 2: ab2ddbc (after the study, for Setup 1.10.54) - the outlooks read only a number or "default", and their own planners refuse any other value with the block's error in its words; question 3 left |
| Guard the rest of the C++ library | question 6: 92ebf6f (after the study, part of cpp11 2.19) - 86 headers, `tests\struct-alignment\library.cpp` |

Each mend's test fails with the compilers of 3ba3180 and passes now: with cpp11 2.18 the six `abi` runs, the three
`static` ones, the four `headers` ones and `c6x-pack8` fail (14); with c90 1.40 `abi41` differs from cl on 43 values
with no `-Zp`, does not compile for the C6747, `pack41c6x` is refused there and `packhdr41` prints `stat 46 18 30`.

What was not changed: the x64 default (it is and stays Microsoft's layout), the `.pro` format, the block,
`docs\GRIDE_Help.html`, the installer. The outlooks were changed after the study only for questions 1 and 2 (ab2ddbc).

## 6. Tests

| Suite | Result |
|---|---|
| cpp11 `tests\struct-alignment\run-struct-alignment.ps1` | 75 ok, 0 failed (50 before; 25 new); 83 ok with `library` (92ebf6f) |
| c90 `tests\run-c90.ps1` | 752 ok, 0 failed, "c90: as expected" (723 before; 29 new) |
| block `common\compile\x64\Release\compile-tests.exe` | 1128 checks, 0 failed |
| Black `GRIDEd\GRIDE\tests\workspace` | 174 checks, 0 failed (run.cmd's steps given by PowerShell: cmd.exe is disabled here); 178 with ab2ddbc |
| Grey `GRIDE 2.0\tests\own-planner`, White `GRIDE 1.0\tests\ccs-edits` (with ab2ddbc) | 155 checks, 0 failed; 92 and 81 (builds) checks, 0 failed |
| Probe against the oracles, after the mends | c90 Windows / cl x64: 586 of 586 with each of no `/Zp`, 1, 2, 4, 8, 16. cpp11 Windows / cl x64: 862 of 862 with each. c90 C6747 / cl6x 8.2.2: 203 of 203. cpp11 C6747, x86_64-linux, arm64-darwin against cl6x 8.3.13 and clang: 283 of 283 each, nothing packed |

Grey's and White's own tests were run with ab2ddbc, the only change to them. The long conformance gates were run
before the merge for Setup 1.10.54 (`gate-results\c90-1.41.json`, `gate-results\cpp11-2.19.json`):

| Gate | Result |
|---|---|
| c90 1.41 | 15 of 16 checks ok: own "c90: as expected", rts6x 40 of 40, grt-conformance 1249 pass and none new, random 23 agreed (1 held by the antivirus, not run), examples 82 built, speed 0 slower. compile-time over its mark on c-tests for the C6747 (+114 % against c90 1.34's figure) |
| cpp11 2.19 | 18 of 19 checks ok: own 1250 pass and 923 refused at -O0, -O1, -O2 with no regression; own-c6747 no regression; volatile, code-section, rts6x 40 of 40, grt-conformance none new, random 24 agreed, examples 82 built, compile-time 0 slower. speed over its mark on one program (sieve, 1.17 beside cl for 1.03) |

Neither of the two comes from this work. c-tests is the folder `Compiler-Ci\tests\cases`, which has grown from the
64 files of c90 1.37 to 81 since its baseline was taken with c90 1.34, and the gates of c90 1.37, 1.38 and 1.39 were
over it the same way; its 18 refused files on the C6747 are the Windows-only `#pragma pack` cases, refused there as
they should be. Over the same 81 files at -O2 for the C6747, best of three, c90 1.40 took 6.95 s and c90 1.41
6.99 s. The sieve was over its mark the same way in cpp11 2.17's gate (1.20 beside cl). Not run: cl x86, C++, the 16 polymorphic types at no `/Zp`, `/Zp8`, `/Zp16` (section 1).

## 7. Questions for the user

1. **A number as a string.** (Done as recommended: ab2ddbc.) Should `"structAlignment": "4"` be 4 everywhere, or an error everywhere? Recommended: an
   error in the outlooks too, shown as the block words it - the outlooks never write the string form, and one reading
   is better than two.
2. **A value that is none of the five.** (Done as recommended: ab2ddbc.) Recommended: the outlooks' own planning paths refuse as the block does and
   name the value, where today they build with 8 in silence.
3. **A configuration's own value.** The block builds with it; no outlook shows or edits it. Either the outlooks show
   the configuration's value in Project Properties (a change to three dialogs), or the block stops reading it (a
   change to the `.pro`'s meaning). Recommended: keep the block as it is and have Project Properties say when the
   active configuration overrides the project's value - read-only is enough for this release.
4. **Packing on the C6747.** cl6x packs; GRIDE refuses. Supporting it means unaligned loads and stores (`LDNW`,
   `STNW`, `LDNDW`, `STNDW`, bytes for 16-bit members) in the C6747 back end of both compilers, and GNU's bit-field
   straddling under packing to match cl6x. Recommended: not for this release; the refusal is clear and safe.
5. **GNU packing rules for x86_64-linux and arm64-darwin.** Only worth doing when those targets link and run.
   Recommended: leave, and take it up with the Linux back end.
6. **The rest of the C++ library's headers.** (Done in cpp11 2.19: 92ebf6f.) Guarding all of them with `pack(push, 8)` makes a `std::string` the same
   in every project whatever its structAlignment, as Microsoft's is. It is about 90 headers and changes no layout for
   a project built with 8. Recommended: do it in the next compiler release, with the `headers` test extended; until
   then Help could say that projects which exchange library objects should use one structAlignment.
