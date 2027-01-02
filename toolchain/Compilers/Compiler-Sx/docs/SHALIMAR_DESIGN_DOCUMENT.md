# Shalimar - consolidated design document

27 December 2026 - G. R. Akhtar

This one document describes Shalimar whole: the language, how it calls C and C++, and the NewShalimar compiler
that implements it. It merges the language guide (`SHALIMAR_LANGUAGE.md`), the design of the C and C++ interface
(`INTEROP.md`) and the design of the compiler (`DESIGN.md`).

**How to read it.** To write programs, read Part I, sections 1 to 10 in order; each adds one idea. To look
something up, go to the [library](#13-the-library), the [messages](#17-messages) or the [grammar](#20-grammar).
To connect C or C++, read [Calling C and C++](#calling-c-and-c) and then Part II for every rule. To work on the
compiler, read Part III.

## Contents

- [Overview](#overview)
- **[Part I. The language](#part-i-the-language)**
  - [1. A first program](#1-a-first-program)
  - [2. How a program is written](#2-how-a-program-is-written)
  - [3. Values and types](#3-values-and-types)
  - [4. Variables and constants](#4-variables-and-constants)
  - [5. Operators](#5-operators)
  - [6. Printing](#6-printing)
  - [7. Decisions and loops](#7-decisions-and-loops)
  - [8. Functions](#8-functions)
  - [9. Arrays](#9-arrays)
  - [10. Text](#10-text)
  - [11. Files](#11-files)
  - [12. Several source files](#12-several-source-files)
  - [13. The library](#13-the-library)
  - [14. The C6747](#14-the-c6747)
  - [15. The compiler's options](#15-the-compilers-options)
  - [16. Traps for the unwary](#16-traps-for-the-unwary)
  - [17. Messages](#17-messages)
  - [18. Limits, and what is not there](#18-limits-and-what-is-not-there)
  - [19. Whole programs](#19-whole-programs)
  - [20. Grammar](#20-grammar)
  - [21. What is new since the legacy document](#21-what-is-new-since-the-legacy-document)
- **[Part II. The C and C++ interface](#part-ii-the-c-and-c-interface)**
  - [22. The idea](#22-the-idea)
  - [23. What was there before](#23-what-was-there-before)
  - [24. The declaration](#24-the-declaration)
  - [25. What crosses, and as what](#25-what-crosses-and-as-what)
  - [26. The bridge](#26-the-bridge)
  - [27. What is refused, and what the program can still do wrong](#27-what-is-refused-and-what-the-program-can-still-do-wrong)
  - [28. What the interface leaves out](#28-what-the-interface-leaves-out)
  - [29. The tests of the interface](#29-the-tests-of-the-interface)
- **[Part III. The compiler](#part-iii-the-compiler)**
  - [30. Modules](#30-modules)
  - [31. The path of a program](#31-the-path-of-a-program)
  - [32. The language against Compiler-Six](#32-the-language-against-compiler-six)
  - [33. Stages](#33-stages)
  - [34. What the compiler leaves out](#34-what-the-compiler-leaves-out)
  - [35. The gate, and the last results](#35-the-gate-and-the-last-results)

---

## Overview

Shalimar is a small language for numeric work: three types, `int`, `real` and `char`, and arrays of them. NewShalimar
compiles it for four targets, `x86_64-windows`, `x86_64-linux`, `arm64-darwin` (macOS) and TI's C6747, `tms6747`.

### Principles

- **An unsafe call to C or C++ does not compile.** It is refused, not stopped when it runs.
- **Only `int`, `real`, `char` and arrays of them cross** to C and C++.
- **The language's checks live in the runtime,** so all targets behave alike. An optimized program makes a check in
  place and calls the runtime only to be stopped by it: the message, the line and the status are the runtime's own.
- **The front and the back share the IR alone.** A new target is a row in `Target.cpp`, a new file in `backend`, and its tools.
- **A fault in GRIDE's tools is mended in GRIDE,** not worked round here.

### Decisions

| Question | Decision (2026-12-23, unless dated) |
|---|---|
| Project | New, beside Compiler-Six; home `Documents/Claude/NewShalimar` |
| Compiler's own source | ISO C++14, as GRIDE's other compilers and tools are; headers are `.h` with `#pragma once`, as theirs. Chosen 2026-12-24 in place of the C++98 it began in. No `new`, no `delete` |
| Language | Compiler-Six's, plus the extensions of [section 32](#32-the-language-against-compiler-six) |
| Targets | x86_64-windows, x86_64-linux, tms6747; and arm64-darwin since 2026-12-26 |
| Back ends write | Assembly text on all of them. Linux and macOS: the system's `c++` finishes. Windows: GRIDE's masm and link. The C6747: GRIDE's asm6x and lnk6x |
| Runtime | Compiler-Six's `shm_*` runtime: a copy in `runtime/`, with 22 functions more and one changed, which [section 32](#the-runtime) lists. A program compiled here needs this runtime; one that Six compiled runs with either |

### Where it stands

| | |
|---|---|
| Language, Part I | In the compiler. The ten minor findings of its first review are not yet mended |
| C and C++ interface, Part II | In the compiler; needs cpp11 2.14 or later |
| Compiler, Part III | Stages 1 to 4 met. The optimizer of stage 4 is there for x86_64-windows, x86_64-linux and tms6747; arm64-darwin compiles one way |

---

# Part I. The language

This is the complete guide to Shalimar as the NewShalimar compiler accepts it: every statement, every operator,
every library function and every message, with examples. Each program was compiled and run on Windows, and on the
C6747 where it can be. The output shown under it is what it printed.

---

## 1. A first program

```
fun <> = main() {
  ? "Hello, world"
}
```

Prints:

```
Hello, world
```

- `fun` begins a function. Every program has one called `main`, and it runs first.
- `<>` lists what the function gives back. `main` gives back nothing.
- `( )` lists what it is given. `main` is given nothing.
- `?` prints, and ends the line.

Save it as `hello.shm`, then compile and run it on Windows:

```bash
shalimar.exe hello.shm
```

```bash
hello.exe
```

`masm.exe`, `link.exe` and the `lib` folder must stand beside `shalimar.exe`.

A slightly larger one, showing most of the language's look:

```
uses sqrt

int COUNT :: 5

fun <real, real> = statistics(v[]: real) {
  real sum : 0.0
  for i < v.row {
    sum +: v[i]
  }
  real mean : sum / v.row

  real spread : 0.0
  for i < v.row {
    spread +: (v[i] - mean) ^ 2
  }
  return (mean, sqrt(spread / v.row))
}

fun <> = main() {
  real marks[COUNT] : {62.0, 71.5, 80.0, 55.5, 91.0}
  <mean, deviation> : statistics(marks)
  ? "mean" mean
  ? "deviation" deviation
}
```

Prints:

```
mean 72.0000000
deviation 12.6293309
```

---

## 2. How a program is written

### Layout

Spaces, blank lines and indentation are yours to use as you like. There are no semicolons: the
compiler can see where a statement ends. Only three things care about lines:

- `?` and `??` must be the **first thing on their line**, and what they print must be on that line.
- What `return` gives back must start on the same line as `return`.
- `include "file"` has a line to itself.

Two short statements may share a line:

```
fun <> = main() {
  a : 1  b : 2
  ? a b
}
```

Prints:

```
1 2
```

At the outer level a program holds only functions, global variables and constants, `uses` lines and
`include` lines. Functions may come in any order.

### Comments

`//` starts a comment, which runs to the end of the line. There is no `/* ... */`.

```
// A whole line.
int n : 5     // Or the rest of one.
```

Inside text, `//` is just two characters: `"http://"`.

### Names

A name starts with a letter or `_`, and goes on with letters, digits and `_`. Capitals matter:
`total` and `Total` are two names. Letters are the plain English ones only, so that two letters
that look alike can never be different names.

These fourteen words belong to the language and cannot be names, in capitals or not:

```
if  else  while  for  to  step  break  continue
fun  return  uses  int  real  char
```

Five more words mean something in one place only, and are ordinary names everywhere else: `row`,
`col` and `dim` after a dot, `prec` in a print line, and `include` at the start of a line. `pi` and
`e` are [constants you may replace](#pi-and-e).

---

## 3. Values and types

Shalimar has three types:

| Type | Size | Holds | Written |
|---|---|---|---|
| `int` | 4 bytes | whole numbers, -2147483648 to 2147483647 | `42` |
| `real` | 8 bytes, IEEE 754 double | about 15 to 16 digits, up to about 1.8e308 | `4.2`, `42.`, `1.5e-3` |
| `char` | 1 byte | one character, code 0 to 255 | `'A'` |

Any of them can be made into an [array](#9-arrays). An array of `char` is [text](#10-text).
There is no separate true-or-false type: 0 is false, and anything else is true.

**A number with a point or an `e` in it is a `real`; any other is an `int`.** So `7` and `7.` are
different, and it matters most in division:

```
fun <> = main() {
  ? 7 / 2
  ? 7. / 2.
  ? 7 / 2.
}
```

Prints:

```
3
3.5000000
3.5000000
```

### Going from one type to another

- **`int` to `real`** happens by itself, wherever a `real` is wanted.
- **`real` to `int`** also happens by itself when the target is an `int`. The fraction is dropped,
  without a word.
- **`char`** converts only when you ask.

Ask with the type's own name:

```
fun <> = main() {
  int k : 2.7
  ? k int(-2.7) real(3)
  ? int('A') char(66) char(int('A') + 2)
}
```

Prints:

```
2 -2 3.0000000
65 B C
```

`int( )` drops the fraction, towards zero. To round instead, use [`round`](#rounding). `trunc` also
drops the fraction, but stays `real`, so it has no upper limit:

```
uses trunc

fun <> = main() {
  ? trunc(3000000000.7)
  ? int(3000000000.7)
}
```

Prints, and stops:

```
3000000000.0000000
Error: line 5: Cannot convert 3000000000.7 to int
```

The lowest `int` cannot be written as one number, since `2147483648` is read before its minus sign and
is too big. Write `-2147483647 - 1`.

A value that does not fit stops the program, rather than turning into a wrong one:

```
fun <> = main() {
  int n : 2147483647
  ? "before"
  ? n + 1
}
```

Prints, and stops:

```
before
Error: line 4: int overflow in '+' - use real
```

A `real` never stops the program: it follows the IEEE rules, giving `inf` or `nan`.

```
fun <> = main() {
  real zero : 0.0
  ? 1.0 / zero zero / zero
  ? 0.1 + 0.2 = 0.3
}
```

Prints:

```
inf nan
0
```

The last line prints 0, for false. Reals are rounded, so compare them within a tolerance:
`abs(x - 0.3) < 1e-9`.

### Characters

A character stands between single quotes. These five need a backslash, in characters and in text:

| Written | Means |
|---|---|
| `\n` | a new line |
| `\t` | a tab |
| `\"` | `"` |
| `\'` | `'` |
| `\\` | `\` |

Any other character can be made from its code: `char(0)`, `char(27)`.

---

## 4. Variables and constants

### Declaring

```
fun <> = main() {
  int count
  int limit : 10
  real rate : 0.5
  char mark : '*'
  char name[20] : "Akhtar"
  real grid[2][3]
  ? count limit rate mark name
  ? grid
}
```

Prints:

```
0 10 0.5000000 * Akhtar
0.000000  0.000000  0.000000
0.000000  0.000000  0.000000
```

A variable declared without a value starts at zero, and text starts empty. Declared inside a loop, it
starts again on every turn. A declaration may stand anywhere a statement may.

### Assigning

`:` puts a value into a variable. `=` never does; it [compares](#5-operators).

```
fun <> = main() {
  int n : 5
  n : n * 2
  n +: 3
  n -: 1
  ? n
}
```

Prints:

```
12
```

| Written | Means |
|---|---|
| `n : 5` | n becomes 5 |
| `n +: 3` | the same as `n : n + 3` |
| `n -: 1` | the same as `n : n - 1` |

An int may be given a real: `n -: 0.5` works out `n - 0.5` in real, and n keeps the whole part, so that 6 becomes 5. The
compiler warns of it, unless what is given is a whole number such as `2.0`.

With an element, as in `v[next()] +: 1`, the index is worked out once: the element that is read is the
one that is written. `+:` and `-:` are for numbers, and `+:` for text; a `char` takes neither.

**A new name may simply be assigned.** It is created there, and takes its type from the value:

```
fun <> = main() {
  x : 3
  y : 2.5
  word : "ready"
  row : {1, 2, 3}
  ? x y word
  ? row
}
```

Prints:

```
3 2.5000000 ready
1  2  3
```

After that its type is fixed. `x : 2.9` here would put 2 in `x`.

### Constants

`::` makes a constant: a single value that nothing can change.

```
int SIZE :: 4
real RATE :: 0.25

fun <> = main() {
  int squares[SIZE]
  for i < SIZE {
    squares[i] : i * i
  }
  ? squares
  ? SIZE * RATE
}
```

Prints:

```
0  1  4  9
1.0000000
```

```
int SIZE :: 4

fun <> = main() {
  SIZE : 5
}
```

The compiler says:

```
constant_changed.shm:4:3: error: 'SIZE' is a constant and cannot be assigned
      SIZE : 5
      ^
```

A constant is one value, never an array. It can be global or inside a function.

### Where a name can be seen

- A name lives from its line to the end of the **block** (`{ ... }`) it was made in.
- Two blocks **side by side** may each have their own variable of the same name.
- A block **inside** another may not declare a name the outer one already has.
- A loop's counter belongs to the loop alone.

```
fun <> = main() {
  int n : 4
  if n > 0 {
    int t : 10
    ? "first" t
  }
  if n > 1 {
    real t : 2.5
    ? "second" t
  }
}
```

Prints:

```
first 10
second 2.5000000
```

### Globals

A variable declared outside every function is global: all functions below that line can use it.

```
int total : 0

fun <> = add(n: int) {
  total +: n
}

fun <> = main() {
  add(5)
  add(7)
  ? total
}
```

Prints:

```
12
```

A global's first value may be worked out, even by calling a function:

```
fun <int> = size() {
  return 3
}

int N : size() * 2

fun <> = main() {
  ? N
}
```

Prints:

```
6
```

Globals are made in the order they are written, before `main` begins. So a first value cannot use a
global from further down.

A local variable may take a global's name. It hides the global in that function, and the compiler
warns you.

### pi and e

`pi` and `e` are ready to use. They cannot be assigned, but a program that wants the name for
itself may declare it.

```
fun <> = main() {
  ? pi e
  real e : 0.001
  ? e
}
```

Prints:

```
3.1415927 2.7182818
0.0010000
```

---

## 5. Operators

From the ones that bind loosest to the ones that bind tightest:

| Operators | Mean |
|---|---|
| `\|` | or |
| `&` | and |
| `=` `!=` `<` `>` `<=` `>=` | equal, not equal, less, greater, less or equal, greater or equal |
| `+` `-` | add, subtract |
| `*` `/` `%` | multiply, divide, remainder |
| `^` | power |
| `-x`, `a[i]`, `a.row`, `f(x)`, `( )` | minus sign, element, size, call, grouping |

```
fun <> = main() {
  ? 2 + 3 * 4
  ? (2 + 3) * 4
  ? 17 % 5
  ? -17 % 5
  ? 7.5 % 2.0
  ? 2 ^ 10
  ? 2 ^ 3 ^ 2
}
```

Prints:

```
14
20
2
-2
1.5000000
1024
512
```

- **Two `int`s give an `int`.** If either is a `real`, the answer is a `real`.
- **`%`** takes its sign from the left side, and works on reals too.
- **`^`** groups from the right: `2 ^ 3 ^ 2` is `2 ^ 9`. Two `int`s need a power of 0 or more, so
  write `2. ^ -2`.
- **A comparison** gives 1 for true and 0 for false, as an `int`.
- **`&` and `|`** work on true and false, not on bits, and always work out **both** sides. So this
  is not safe when `i` may be past the end: `if i < v.row & v[i] > 0`. Put one `if` inside the
  other instead.
- **There is no "not".** Compare with 0: `if done = 0`.

```
fun <> = main() {
  int age : 30
  ? age > 18 & age < 65
  ? age < 18 | age > 65
  ? 6 & 3
}
```

Prints:

```
1
0
1
```

**A minus sign binds tighter than `^`:**

```
fun <> = main() {
  ? -2 ^ 2
  ? -(2 ^ 2)
}
```

Prints:

```
4
-4
```

Which operators each type takes:

| | Arithmetic | Compare | `+` |
|---|---|---|---|
| `int`, `real` | yes | yes | adds |
| `char` | no: use `int(c)` | yes, with another `char` | joins, if the other side is text |
| text | no | yes, with other text | joins |
| other arrays | no | no | no |

---

## 6. Printing

`?` prints its items and ends the line. `??` prints them and stays on the line. Items need only a
space between them, and each is printed with a space after it.

```
fun <> = main() {
  int n : 3
  ? "n is" n "and its square" n * n
  for i < 5 {
    ?? i
  }
  ?
  ? "done"
}
```

Prints:

```
n is 3 and its square 9
0 1 2 3 4
done
```

A `?` alone just ends the line.

**Watch the minus sign and brackets.** Items are separated by nothing but a space, so `? x -1` is
one item, `x - 1`, and `? x (-1)` is a call to a function `x`. Put the negative first, `? -1 x`, or
in a variable of its own.

### Decimal places

A `real` prints with 7 decimal places, or 6 inside an array. `prec(n)` changes that, from where it
stands **until it is changed again**, on later lines too:

```
fun <> = main() {
  real x : 1. / 3.
  ? x
  ? prec(3) x prec(12) x
  ? x
  ? prec(-1) x
}
```

Prints:

```
0.3333333
0.333 0.333333333333
0.333333333333
0.3333333
```

`n` runs from 0 to 24, and a larger one counts as 24. `prec(-1)`, or anything below 0, goes back to the
usual 7 and 6. Printing **rounds**, where `int( )` drops the fraction:

```
fun <> = main() {
  ? prec(0) 2.7 int(2.7)
  ? prec(500) 0.5
}
```

Prints:

```
3 2
0.500000000000000000000000
```

From 1e15 up, a `real` prints in a short form instead, such as `1.5e+300`.

### Arrays

An array of numbers prints as a grid, lined up on the right. A label before a grid of several rows
gets a line of its own:

```
fun <> = main() {
  int v[4] : {1, 20, 300, 4}
  real m[2][2] : {{1., 2.5}, {100., 4.}}
  ? "v" v
  ? "m" prec(2) m
}
```

Prints:

```
v   1   20  300    4
m
  1.00    2.50
100.00    4.00
```

Text prints as text. A **table** of text prints its characters spaced out as a grid, so
[print it row by row](#tables-of-text).

---

## 7. Decisions and loops

### if

```
fun <> = grade(mark: int) {
  if mark >= 80 {
    ? mark "distinction"
  } else if mark >= 50 {
    ? mark "pass"
  } else {
    ? mark "fail"
  }
}

fun <> = main() {
  grade(91)
  grade(63)
  grade(20)
}
```

Prints:

```
91 distinction
63 pass
20 fail
```

The braces are always needed, and brackets round the condition are not. The condition is a single
value: 0 is false, and anything else is true.

### while

```
fun <> = main() {
  int n : 27
  int steps : 0
  while n != 1 {
    if n % 2 = 0 {
      n : n / 2
    } else {
      n : 3 * n + 1
    }
    steps +: 1
  }
  ? "steps" steps
}
```

Prints:

```
steps 111
```

### for

There are two forms, and either may have a `step`:

| Written | Counts |
|---|---|
| `for i < n` | 0, 1, ... n - 1 |
| `for i : a to b` | a, a + 1, ... b, with b included |
| `for i : 10 to 1 step -3` | 10, 7, 4, 1 |
| `for x : 0.0 to 1.0 step 0.25` | 0, 0.25, 0.5, 0.75, 1 |

```
fun <> = main() {
  for i < 4 {
    ?? i
  }
  ?
  for i : 10 to 1 step -3 {
    ?? i
  }
  ?
  for x : 0.0 to 1.0 step 0.25 {
    ?? prec(2) x
  }
  ?
}
```

Prints:

```
0 1 2 3
10 7 4 1
0.00 0.25 0.50 0.75 1.00
```

- The counter is made by the loop and gone after it. If any of the numbers is a `real`, so is the
  counter.
- The bounds and the step are worked out **once**, before the loop starts.
- Assigning to the counter inside the loop does not change how often the loop runs.
- A loop with nowhere to go runs no times, without a word. So going over the columns of an array that
  has none does nothing.
- A `real` counter is the start and so many steps, and the end is included when a whole number of
  steps reaches it: `for x : 0.0 to 0.3 step 0.1` counts 0, 0.1, 0.2 and 0.3, though three times 0.1 is a
  shade over 0.3. An end the steps miss is not reached: `0.0 to 1.0 step 0.3` stops at 0.9.
- `for i < n` always stops at n - 1, for `real`s too: `for i < 2.9` counts 0 and 1.
- A `real` bound of `inf` or `nan` stops the program, as does a step of 0.

```
fun <> = main() {
  int v[3]
  for j < v.col {
    ? "never printed"
  }
  for i < 2.9 {
    ?? i
  }
  ?
}
```

Prints:

```
0.0000000 1.0000000
```

### break and continue

`break` leaves the loop it stands in. `continue` goes on to that loop's next turn.

```
fun <> = main() {
  for i < 100 {
    if i % 2 = 0 { continue }
    if i > 9 { break }
    ?? i
  }
  ?
}
```

Prints:

```
1 3 5 7 9
```

With one loop inside another, they act on the inner one only.

---

## 8. Functions

```
fun <what it gives back> = name(what it is given) {
  ...
}
```

### Giving back nothing, one value, or several

```
fun <> = greet(name[]: char) {
  ? "Hello," name
}

fun <int> = square(n: int) {
  return n * n
}

fun <int, int> = divide(a: int, b: int) {
  return (a / b, a % b)
}

fun <> = main() {
  greet("Akhtar")
  ? square(12)
  <quotient, remainder> : divide(17, 5)
  ? quotient remainder
}
```

Prints:

```
Hello, Akhtar
144
3 2
```

- The `< >` list holds **types**, not names. Each may be `int`, `real` or `char`, never an array.
- One value is used directly, as in `? square(12)`. Used that way, a function that gives several
  yields its first.
- Several come back in brackets, `return (x, y)`, and are taken with `<x, y> : f(...)`. Names that
  do not exist yet are created. This form also takes a single value: `<root> : sqrt(16.0)`.
- A function that gives something back must `return` on every path through it.
- `return` alone leaves a function that gives back nothing.
- A call may stand alone as a statement. What it gives back is then dropped.

### What a function is given

Each is written `name: type`, with `[]` for each dimension of an array.

| Written | Given | Changing it inside |
|---|---|---|
| `n: int` | a copy | leaves the caller's alone |
| `&n: int` | the caller's variable | changes the caller's |
| `v[]: real` | the caller's array | changes the caller's |
| `m[][]: real` | the caller's matrix | changes the caller's |

```
fun <> = by_value(n: int) {
  n : 100
}

fun <> = by_reference(&n: int) {
  n : 100
}

fun <> = fill(v[]: real, x: real) {
  for i < v.row {
    v[i] : x
  }
}

fun <> = main() {
  int n : 5
  by_value(n)
  ? n
  by_reference(n)
  ? n
  real v[3]
  fill(v, 1.5)
  ? v
}
```

Prints:

```
5
100
1.500000  1.500000  1.500000
```

**This is how a function gives back an array or text:** the caller declares it and passes it in, and
the function fills it.

- For `&n` the caller must pass a variable or an element of exactly that type. An element's index is
  worked out once, before the call: `bump(v[next()])` changes the element it was given.
- `&n` is the caller's variable itself, from the first statement of the function to the last: a change
  to it is seen at once through any other name the variable has, be it a global or a second `&`
  argument given the same variable. One case differs: a `char` that is an element of a text, as in
  `upper(s[0])`, is copied in and written back when the function returns.
- An array must match in type and in number of dimensions. It can be any size: ask with `.row`.
- One row of a matrix can be passed where a `v[]` is wanted: `fill(m[1], 0.0)`.
- The number of arguments must be exact.

### Functions that call themselves

```
fun <int> = factorial(n: int) {
  if n < 2 {
    return 1
  }
  return n * factorial(n - 1)
}

fun <> = main() {
  ? factorial(10)
}
```

Prints:

```
3628800
```

A function that never stops calling itself is caught, not left to crash:

```
fun <int> = forever(n: int) {
  return forever(n + 1)
}

fun <> = main() {
  ? forever(0)
}
```

Prints, and stops:

```
Error: line 2: Recursion too deep in 'forever' (limit 128)
```

The limit is 256 divided by one more than the number of arguments: 128 deep for one argument, 85
for two. All functions together may be 1024 deep.

These are the most there can be. Each call in progress also takes room on the stack for every name
of the function, and the stack is 8 megabytes on Windows and 1 megabyte on the C6747, unless the program
is linked with another size, and on Linux and macOS it is what the user's limit allows; the program finds out which. A long function that calls itself may fill it sooner, and the program then stops with
`Stack full in 'f' - too many calls deep for what each holds`.

---

## 9. Arrays

An array is declared with its size, and counted from 0.

```
fun <> = main() {
  int v[5] : {10, 20, 30}
  v[4] : 99
  ? v
  ? v[0] v[4] v.row

  real m[2][3] : {{1., 2., 3.}, {4., 5., 6.}}
  m[1][2] : 0.5
  ? prec(1) m
  ? m.row "rows" m.col "columns"
}
```

Prints:

```
10  20  30   0  99
10 99 5
1.0  2.0  3.0
4.0  5.0  0.5
2 rows 3 columns
```

- What a list in braces does not cover is zero.
- The size may be worked out as the program runs: `real v[n + 1]`. It must be 1 or more.
- There may be any number of dimensions: `int cube[2][3][4]`.
- An index outside the array stops the program:

```
fun <> = main() {
  int v[3]
  int i : 3
  v[i] : 1
}
```

Prints, and stops:

```
Error: line 4: Index 3 out of range 0...2
```

### Asking the size

| Written | Gives |
|---|---|
| `a.row` | the size of the first dimension |
| `a.col` | the size of the second |
| `a.dim(n)` | the size of dimension n, counted from 0 |
| `len(a)` | the same as `a.row`, after `uses len` |

A dimension the array does not have gives -1. The sizes can be read but not assigned.

### Lists in braces

A list in braces gives an array its values, a row in each inner pair. It can also **create** the array,
which then has the list's size and type:

```
fun <> = main() {
  steps : {{1, 2, 3}, {4, 5, 6}}
  ? steps
  ? steps.row "rows" steps.col "columns"
}
```

Prints:

```
1  2  3
4  5  6
2 rows 3 columns
```

Nothing else can create an array, except text: for `b : a` with arrays, declare `b` first.

### Omitted entries

An entry left empty in a list is a zero of the array's type. The commas alone fix the shape, which makes
a sparse matrix easy to write:

```
fun <> = main() {
  M : {{1.0,,}, {,1.0,}, {,,1.0}}
  K : {{,,}, {,,}, {1., 1., 1.}}
  ? prec(0) M
  ? K
}
```

Prints:

```
1  0  0
0  1  0
0  0  1
0  0  0
0  0  0
1  1  1
```

**A list for a matrix is complete.** Its rows are equally long, every entry left out has its comma, and it
is as large as the matrix it fills:

```
fun <> = main() {
  int x[2][2] : {{,}, {,5}}
  ? x
  x : {{7, }, {, 8}}
  ? x
}
```

Prints:

```
0  0
0  5
7  0
0  8
```

A list that stops short is refused, whether it makes the matrix or fills one:

```
fun <> = main() {
  j : {{1., 2., 3.}, {4.}}
  int m[3][3] : {{9, 9}, {9, 9}}
  ? j m
}
```

The compiler says:

```
short.shm:2:1: error: The rows of a list must be equally long: one has 3, another 1
      j : {{1., 2., 3.}, {4.}}
    ^
short.shm:3:1: error: A list of 2 x 2 does not fill an array of 3 x 3: write every entry, or its comma
      int m[3][3] : {{9, 9}, {9, 9}}
    ^
```

Where only the running program knows the size, as in `int m[n][n]` or a parameter `m[][]`, a list of
another size stops it: `A list with 2 in dimension 0 does not fill an array with 3`.

Rows of text may differ, since each text has a length of its own.

**A single row may stop short.** What a list of one dimension leaves out is zero, even when the array
already held something:

```
fun <> = main() {
  int v[5] : {9, 9, 9, 9, 9}
  v : {1, , 3}
  ? v
}
```

Prints:

```
1  0  3  0  0
```

**A comma at the end makes one more entry.** `{1., 2.,}` has three, and the last is zero:

```
fun <> = main() {
  a : {1., 2.,}
  b : {,1.5,}
  ? a.row prec(1) a
  ? b.row b
}
```

Prints:

```
3 1.0  2.0  0.0
3 0.0  1.5  0.0
```

**A whole row may be left out.** It is a row of zeros, in the shape of the first row that is written:

```
fun <> = main() {
  K : {, {1., 2.}, }
  ? prec(0) K
}
```

Prints:

```
0  0
1  2
0  0
```

**A gap has no type.** The type comes from the first entry that is written, in whichever row, so
`{,1.5,}` is a list of `real`s. When nothing is written there is a shape but no type, so such a list
cannot create an array:

```
fun <> = main() {
  Z : {{,,}, {,,}}
}
```

The compiler says:

```
allblank.shm:2:3: error: An all-blank literal cannot create 'Z'
      Z : {{,,}, {,,}}
      ^
```

Declare the array, and the same list is fine: `real Z[2][3] : {{,,}, {,,}}` is all zeros.

### Copying

Assigning a whole array **copies** it into the space already there. What is left over becomes zero,
and what does not fit is dropped.

```
fun <> = main() {
  int a[3] : {1, 2, 3}
  int b[5] : {9, 9, 9, 9, 9}
  b : a
  a[0] : 100
  ? b
}
```

Prints:

```
1  2  3  0  0
```

A declaration can take its first values from another array in the same way:

```
fun <> = main() {
  int a[2] : {1, 2}
  int b[4] : a
  a[0] : 9
  ? b
}
```

Prints:

```
1  2  0  0
```

### Rows are shared, not copied

Assigning **one row** of a matrix of numbers is different. It does not copy the values: the row becomes
the very array you assigned, so the two change together. (A row of text is copied, and keeps its room:
see [tables of text](#tables-of-text).)

```
fun <> = main() {
  int m[2][3] : {{1, 2, 3}, {4, 5, 6}}
  m[0] : m[1]
  m[1][0] : 99
  ? m
}
```

Prints:

```
99   5   6
99   5   6
```

Both rows show 99. To copy a row, copy its elements:

```
fun <> = main() {
  int m[2][3] : {{1, 2, 3}, {4, 5, 6}}
  for j < m.col {
    m[0][j] : m[1][j]
  }
  m[1][0] : 99
  ? m
}
```

Prints:

```
 4   5   6
99   5   6
```

A list in braces is always a new row, so `m[0] : {7, 8, 9}` is safe.

A row of numbers keeps its length. What replaces it, a list or an array, must be as long, so the rows of
a matrix are always equal:

```
fun <> = main() {
  int m[2][3] : {{1, 2, 3}, {4, 5, 6}}
  int w[2] : {7, 8}
  m[0] : {7, 8}
  m[1] : w
  ? m
}
```

The compiler says:

```
rows.shm:4:1: error: A list of 2 does not fill an array of 3: write every entry, or its comma
      m[0] : {7, 8}
    ^
rows.shm:5:1: error: An array of 2 cannot replace one of 3
      m[1] : w
    ^
```

Where only the running program knows the lengths, it stops: `An array of 2 does not match one of 3`.

---

## 10. Text

Text is an array of `char`. The size declared is the room there is, and one place is kept for the
mark that ends the text, `char(0)`. So `char name[20]` holds up to 19 characters.

```
uses strlen

fun <> = main() {
  char name[20] : "Akhtar"
  ? name
  ? "length" strlen(name) "room" name.row
  ? "first" name[0] "last" name[strlen(name) - 1]
  name[0] : 'a'
  ? name
}
```

Prints:

```
Akhtar
length 6 room 20
first A last r
akhtar
```

### Joining

`+` joins two texts, or text and a character. `+:` adds to the end.

```
fun <> = main() {
  char line[40] : "one"
  line +: ", two"
  line +: '!'
  ? line
  greeting : "Good " + "morning"
  ? greeting
}
```

Prints:

```
one, two!
Good morning
```

**What does not fit is cut, without a word.** A name made by assigning has room for that first text
and no more, so give text that will grow a declared size:

```
fun <> = main() {
  short : "ab"
  short +: "cdef"
  ? short

  char roomy[20] : "ab"
  roomy +: "cdef"
  ? roomy
}
```

Prints:

```
ab
abcdef
```

A number cannot be joined to text. Print them side by side, or build the digits yourself.

### Comparing

All six comparisons work on text, by character code. Capitals come before small letters.

```
fun <> = main() {
  char a[10] : "apple"
  char b[50] : "apple"
  ? a = b
  ? "apple" < "banana"
  ? "Zebra" < "apple"
}
```

Prints:

```
1
1
1
```

### Looking at each character

```
uses strlen, tolower

fun <int> = vowels(s[]: char) {
  int count : 0
  for i < strlen(s) {
    char c : char(tolower(int(s[i])))
    if c = 'a' | c = 'e' | c = 'i' | c = 'o' | c = 'u' {
      count +: 1
    }
  }
  return count
}

fun <> = main() {
  ? vowels("Pakistan is a great nation")
}
```

Prints:

```
10
```

### Tables of text

A `char` array of two dimensions holds a text in each row.

```
uses strlen

fun <> = main() {
  char day[3][12]
  day[0] : "Monday"
  day[1] : "Tuesday"
  day[2] : "Wed"
  day[2] +: "nesday"
  for i < day.row {
    ? i + 1 day[i] strlen(day[i])
  }
}
```

Prints:

```
1 Monday 6
2 Tuesday 7
3 Wednesday 9
```

With a list of texts you need not count anything. Leave the brackets empty, and the table takes its
size from the list:

```
fun <> = main() {
  char fruit[][] : {"apple", "banana", "fig"}
  ? fruit.row fruit.col
  ? fruit[1]
}
```

Prints:

```
3 7
banana
```

The width is the longest text and one more for the end mark.

**A row keeps the room its table was declared with.** Text assigned to a row is copied into it, and
cut to fit like any other text. The row is not shared with what was assigned, as a
[row of numbers](#rows-are-shared-not-copied) is:

```
fun <> = main() {
  char name[10] : "Ali"
  char list[2][6]
  list[0] : name
  list[1] : "Muhammad"
  name : "Omar"
  ? list[0] list[1]
}
```

Prints:

```
Ali Muham
```

### Text of several lines

`"""` opens a text of several lines, and `"""` on a line of its own closes it. Each line becomes a
row of the table.

```
fun <> = main() {
  char paragraph[][] : """
    Pakistan is a great nation.
    They are tolerant, hospitable,
    and peace loving people.
    """
  for i < paragraph.row {
    ? paragraph[i]
  }
  ? paragraph.row "lines"
}
```

Prints:

```
Pakistan is a great nation.
They are tolerant, hospitable,
and peace loving people.
3 lines
```

- **The closing `"""` marks the left margin.** Spaces to the left of it are dropped, and any
  further in are kept.
- A `"` inside needs no backslash. `\n`, `\t` and `\\` work as in other text.
- An empty line gives an empty row.

---

## 11. Files

| Call | Does | Gives |
|---|---|---|
| `open(name)` | opens a file to read | the file's number, or -1 |
| `create(name)` | makes a new file to write, emptying an old one | the file's number, or -1 |
| `read(f)` | reads one character | its code, or -1 at the end |
| `write(f, code)` | writes one character | its code, or -1 |
| `close(f)` | finishes with the file | 0, or -1 |
| `writeall(f, table)` | writes a table of text, a line for each row | the number of lines, or -1 |
| `table : readall(f)` | fills a table of text, a row for each line | |
| `rename(old, new)` | renames a file | 0; failure stops the program |
| `remove(name)` | deletes a file | 0; failure stops the program |

All are borrowed with `uses`. Always `close` a file you have written, or its end may be lost.

### A character at a time

```
uses open, create, read, write, close, strlen, remove

fun <> = main() {
  char text[20] : "two\nlines\n"
  int f : create("note.txt")
  for i < strlen(text) {
    write(f, int(text[i]))
  }
  close(f)

  int lines : 0
  f : open("note.txt")
  int c : read(f)
  while c >= 0 {
    if c = int('\n') {
      lines +: 1
    }
    c : read(f)
  }
  close(f)
  ? "lines" lines
  remove("note.txt")
}
```

Prints:

```
lines 2
```

### A whole text at once

```
uses open, create, close, writeall, readall, remove

fun <> = main() {
  char poem[][] : {"first line", "second line", "third line"}
  int f : create("poem.txt")
  ? "written" writeall(f, poem)
  close(f)

  char copy[5][40]
  f : open("poem.txt")
  copy : readall(f)
  close(f)
  for i < copy.row {
    ? i "[" + copy[i] + "]"
  }
  remove("poem.txt")
}
```

Prints:

```
written 3
0 [first line]
1 [second line]
2 [third line]
3 []
4 []
```

- The table must exist before `readall` fills it. Spare rows become empty.
- **A line is read whole**, even if it is longer than the row was declared. The row then has that
  line's room.
- If the file has more lines than the table has rows, reading stops when the table is full. The next
  `readall(f)` goes on from there.

### When a file is not there

```
uses open

fun <> = main() {
  int f : open("no-such-file.txt")
  if f < 0 {
    ? "cannot open it"
  }
}
```

Prints:

```
cannot open it
```

Up to 16 files can be open at once. There is no way to add to the end of a file: read it, then
write it out again with the new part.

---

## 12. Several source files

### include

`include` takes another Shalimar file into this one.

`shapes.shm`:

```
fun <real> = circle(radius: real) {
  return pi * radius ^ 2
}
```

`area.shm`:

```
include "shapes.shm"

fun <> = main() {
  ? circle(2.0)
}
```

Prints:

```
12.5663706
```

**Compile only the file that has `main()`.** The others come in through their `include` lines, and
one program is made:

```bash
shalimar.exe area.shm
```

- `include` stands alone on its line, outside every function.
- The name is looked for from the folder of the file that includes it.
- An included file may include others. Each file is taken once, however often it is asked for, and
  whether or not its name is spelled the same way each time (`"shapes.shm"`, `"./shapes.shm"`).
- Messages name the file and the line in it.
- Only one file may have a `main()`.

**Several files on the command line** are another way, and the one GRIDE's projects use:

```bash
shalimar.exe area.shm shapes.shm
```

- The first is the program. From each of the others, the library files, come only the functions that the program
  calls, those that they call in turn, and with them their file's globals and `uses` lines.
- A library file may have a `main()` of its own, with which it runs alone; here it is left out.
- A call means the function of the file it stands in, then the program's, then a library's. Two functions of one name
  that are both called are refused.
- A global of a library belongs to that file and those after it: the program, which comes first, cannot name it.

### Calling C and C++

A function written in C90 or C++11 is declared with `uses` and its heading:

```
uses <real> = mean(v[n]: real)
uses <> = stats::spread(v[n]: real, &low: real, &high: real)
```

- **One function, one header, and the header has the function's name:** `mean` is in `mean.h`, `spread` in
  `spread.h`, beside the file that holds the declaration. One C or C++ source may hold several functions.
- For a function whose header has another name, write a header that includes it. `strcmp.h` holds one line,
  `#include <string.h>`.
- **`::` says that the function is C++.** The program calls it by the last part of its name: `spread(v, low,
  high)`. A C++ function outside every namespace is written `::multiply`. Without `::` the function is C.
- **`v[n]` says that the function takes an array, and then its count.** The call gives only the array:
  `mean(v)`. The count is read off the array, so it cannot be wrong. A matrix `m[r][c]` is followed by its
  rows and then its columns.
- Where the function takes the count elsewhere, write `n: int` in that place: `f(v[n]: real, by: real, n: int)`.
- Write **every** input that the function has. An `int` left out just after `v[n]` would be given the count.
- `&` is a variable that the function sets.
- `int`, `real` and `char` cross, and arrays of them of one or two dimensions. Nothing else does.

Name the C or C++ source with `--with`, and it is compiled and linked too:

```bash
shalimar.exe balance.shm --with=balance.c
```

```bash
shalimar.exe --target=tms6747 balance.shm --with=balance.c
```

**A call that could be unsafe does not compile.** The declaration is checked against the real header: the
types, the number of inputs, what is answered, and that every array the function may write has its count.

The four programs below are in `examples/interface`. Each prints the same on Windows and on the C6747.

#### C, with single values

`real` is C's `double`, and `int` is its `int`.

`balance.shm`:

```
// C, single values: an int and reals go over, a real comes back.
uses <real> = balance(amount: real, rate: real, years: int)

fun <> = main() {
  ? prec(2) balance(1000.0, 5.0, 1) balance(1000.0, 5.0, 10)
}
```

`balance.h`:

```c
double balance(double amount, double rate, int years);
```

`balance.c`:

```c
#include "balance.h"

double balance(double amount, double rate, int years)
{
    while (years-- > 0) amount += amount * rate / 100.0;
    return amount;
}
```

Prints:

```
1050.00 1628.89
```

#### C, with an array

C gets the array itself, not a copy, so what `shift` writes is seen here. Two functions have two headers, and
share one source.

`readings.shm`:

```
// C, an array: n counts v, and the call leaves it out.
uses <real> = mean(v[n]: real)
uses <> = shift(v[n]: real, by: real)

fun <> = main() {
  real v[5] : {4.0, 9.5, 1.5, 7.0, 3.0}
  ? mean(v)
  shift(v, 0.5)
  ? prec(1) v
}
```

`mean.h`:

```c
double mean(const double *values, int count);
```

`shift.h`:

```c
void shift(double *values, int count, double by);
```

`readings.c`:

```c
#include "mean.h"
#include "shift.h"

double mean(const double *values, int count)
{
    double sum = 0.0;
    int i;
    for (i = 0; i < count; i++) sum += values[i];
    return sum / count;
}

void shift(double *values, int count, double by)
{
    int i;
    for (i = 0; i < count; i++) values[i] += by;
}
```

Prints:

```
5.0000000
 4.5  10.0   2.0   7.5   3.5
```

#### C++, by reference

`&low: real` meets `double &low`: a reference to a reference, with no pointer.

`spread.shm`:

```
// C++, by reference: the function sets the caller's own variables.
uses <> = stats::spread(v[n]: real, &low: real, &high: real)

fun <> = main() {
  real v[5] : {4.0, 9.5, 1.5, 7.0, 3.0}
  real low
  real high
  spread(v, low, high)
  ? "from" low "to" high
}
```

`spread.h`:

```cpp
#pragma once

namespace stats {
void spread(const double *values, int count, double &low, double &high);
}
```

`spread.cpp`:

```cpp
#include "spread.h"
#include <algorithm>

void stats::spread(const double *values, int count, double &low, double &high) {
    const auto ends = std::minmax_element(values, values + count);
    low = *ends.first;
    high = *ends.second;
}
```

Prints:

```
from 1.5000000 to 9.5000000
```

#### C++, with a matrix

A matrix goes over as a pointer to each row, `double *const *`. Each array has counts of its own. An
exception stops the program with its message.

`multiply.shm`:

```
// C++, a matrix: a pointer to each row, with the counts of rows and columns.
uses <> = ::multiply(m[r][c]: real, x[n]: real, y[k]: real)

fun <> = main() {
  real m[2][3] : {{1., 2., 3.}, {4., 5., 6.}}
  real x[3] : {1., 0., 2.}
  real y[2]
  multiply(m, x, y)
  ? prec(1) y
}
```

`multiply.h`:

```cpp
#pragma once

// y = m x
void multiply(const double *const *m, int rows, int columns, const double *x, int nx, double *y, int ny);
```

`multiply.cpp`:

```cpp
#include "multiply.h"
#include <stdexcept>

void multiply(const double *const *m, int rows, int columns, const double *x, int nx, double *y, int ny) {
    if (nx != columns || ny != rows) throw std::invalid_argument("the sizes do not agree");
    for (int i = 0; i < rows; ++i) {
        y[i] = 0.0;
        for (int j = 0; j < columns; ++j) y[i] += m[i][j] * x[j];
    }
}
```

Prints:

```
 7.0  16.0
```

#### What is refused

```
uses <real> = mean(v[]: real, n: int)
fun <> = main() {
  real v[2]
  ? mean(v, 100)
}
```

The bridge answers `the function takes a pointer: say what counts it, as v[n]`. With `v[n]` the call is
`mean(v)`, and there is no count to get wrong.

Refused in the same way: an `int` where the function takes a `short`, a `real` where it takes a `float`,
an answer left out, `bool`, enums, structures, and functions such as `printf` that take anything. What C or
C++ does inside its own code cannot be seen. Only a write just past an array's end, and an exception, stop
the program there. [Part II](#part-ii-the-c-and-c-interface) has every rule.

---

## 13. The library

A library function must be **borrowed** before it is called:

```
uses sin, cos, sqrt
```

- `uses` stands outside every function. One line may name several, and there may be several lines.
- A borrowed name cannot also be a variable in that program.
- If you write a function of the same name yourself, yours is used.
- Borrowing a function and never calling it is no error, and adds nothing to the program.
- `c.name(...)` calls a C function without borrowing it: `c.sqrt(2.0)`. This works for every
  function in this section except `max`, `min`, `len`, `writeall` and `readall`.

In the tables, `x` and `y` are `real`, `n` is `int`, `s` and `t` are text, and `c` is a character's
code. An `int` may be given wherever a `real` is wanted. The last column is what the example
printed.

### Everyday mathematics

| Function | Gives | Example | Prints |
|---|---|---|---|
| `abs(x)` | the size of x without its sign; an `int` stays an `int` | `? abs(-5) abs(-2.5)` | `5 2.5000000` |
| `fabs(x)` | the same, always `real` | `? fabs(-5)` | `5.0000000` |
| `max(x, y)` | the larger; two `int`s give an `int` | `? max(3, 8) max(1.5, 0.5)` | `8 1.5000000` |
| `min(x, y)` | the smaller; two `int`s give an `int` | `? min(3, 8)` | `3` |
| `sqrt(x)` | square root; `nan` below 0 | `? sqrt(16.0)` | `4.0000000` |
| `cbrt(x)` | cube root, below 0 too | `? cbrt(-27.0)` | `-3.0000000` |
| `pow(x, y)` | x to the power y, as `x ^ y` | `? pow(2.0, 0.5)` | `1.4142136` |
| `hypot(x, y)` | the long side of a right triangle | `? hypot(3.0, 4.0)` | `5.0000000` |
| `exp(x)` | e to the power x | `? exp(1.0)` | `2.7182818` |
| `log(x)` | natural logarithm | `? log(10.0)` | `2.3025851` |
| `log10(x)` | logarithm to base 10 | `? log10(1000.0)` | `3.0000000` |
| `log2(x)` | logarithm to base 2 | `? log2(8.0)` | `3.0000000` |
| `fmod(x, y)` | remainder, as `x % y` | `? fmod(7.5, 2.0)` | `1.5000000` |
| `labs(n)` | the size of an `int` | `? labs(-9)` | `9` |

### Angles

All angles are in **radians**. For degrees, multiply by `pi / 180.`.

| Function | Gives | Example | Prints |
|---|---|---|---|
| `sin(x)` | sine | `? sin(pi / 6.)` | `0.5000000` |
| `cos(x)` | cosine | `? cos(pi / 3.)` | `0.5000000` |
| `tan(x)` | tangent | `? tan(pi / 4.)` | `1.0000000` |
| `asin(x)` | the angle whose sine is x | `? asin(1.0)` | `1.5707963` |
| `acos(x)` | the angle whose cosine is x | `? acos(0.0)` | `1.5707963` |
| `atan(x)` | the angle whose tangent is x | `? atan(1.0)` | `0.7853982` |
| `atan2(y, x)` | the angle of the point (x, y), in the right quarter | `? atan2(1.0, -1.0)` | `2.3561945` |
| `sinh(x)` | hyperbolic sine | `? sinh(1.0)` | `1.1752012` |
| `cosh(x)` | hyperbolic cosine | `? cosh(1.0)` | `1.5430806` |
| `tanh(x)` | hyperbolic tangent | `? tanh(1.0)` | `0.7615942` |
| `asinh(x)` | the inverse of `sinh` | `? asinh(1.0)` | `0.8813736` |
| `acosh(x)` | the inverse of `cosh` | `? acosh(2.0)` | `1.3169579` |
| `atanh(x)` | the inverse of `tanh` | `? atanh(0.5)` | `0.5493061` |

### Rounding

| Function | Gives | Example | Prints |
|---|---|---|---|
| `round(x)` | to the nearest whole, halves away from 0 | `? round(2.5) round(-2.5)` | `3.0000000 -3.0000000` |
| `floor(x)` | down | `? floor(-2.5)` | `-3.0000000` |
| `ceil(x)` | up | `? ceil(-2.5)` | `-2.0000000` |
| `trunc(x)` | towards 0 | `? trunc(-2.5)` | `-2.0000000` |
| `rint(x)` | to the nearest whole, halves to the even one | `? rint(2.5) rint(3.5)` | `2.0000000 4.0000000` |
| `nearbyint(x)` | the same as `rint` | `? nearbyint(2.5)` | `2.0000000` |
| `lround(x)` | as `round`, giving an `int` | `? lround(2.5)` | `3` |
| `llround(x)` | the same as `lround` here | `? llround(-2.5)` | `-3` |
| `lrint(x)` | as `rint`, giving an `int` | `? lrint(2.5)` | `2` |
| `llrint(x)` | the same as `lrint` here | `? llrint(3.5)` | `4` |

The first six give a `real`, so they work for numbers too large for an `int`. The last four stop the
program when the answer is one.

### Taking numbers apart, and special functions

| Function | Gives | Example | Prints |
|---|---|---|---|
| `modf(x)` | gives two: the fraction and the whole part | `<a, b> : modf(3.75)` | `0.7500000 3.0000000` |
| `frexp(x)` | gives two: a fraction and a power of 2 | `<a, k> : frexp(40.0)` | `0.6250000 6` |
| `ldexp(x, n)` | x times 2 to the power n | `? ldexp(0.625, 6)` | `40.0000000` |
| `scalbn(x, n)` | the same as `ldexp` | `? scalbn(1.5, 3)` | `12.0000000` |
| `scalbln(x, n)` | the same as `ldexp` | `? scalbln(1.5, 3)` | `12.0000000` |
| `ilogb(x)` | the power of 2 in x, as an `int` | `? ilogb(40.0)` | `5` |
| `logb(x)` | the power of 2 in x, as a `real` | `? logb(40.0)` | `5.0000000` |
| `fma(x, y, z)` | x * y + z, rounded once | `? fma(2.0, 3.0, 4.0)` | `10.0000000` |
| `fmax(x, y)` | the larger, always `real` | `? fmax(3, 8)` | `8.0000000` |
| `fmin(x, y)` | the smaller, always `real` | `? fmin(3, 8)` | `3.0000000` |
| `fdim(x, y)` | x - y, or 0 if that is below 0 | `? fdim(5.0, 3.0) fdim(3.0, 5.0)` | `2.0000000 0.0000000` |
| `copysign(x, y)` | x with the sign of y | `? copysign(3.0, -1.0)` | `-3.0000000` |
| `remainder(x, y)` | what is left after the nearest multiple of y | `? remainder(7.0, 4.0)` | `-1.0000000` |
| `remquo(x, y)` | gives two: that remainder, and the low bits of the multiple | `<a, k> : remquo(7.0, 4.0)` | `-1.0000000 2` |
| `nextafter(x, y)` | the next `real` after x, towards y | `? nextafter(1.0, 2.0) > 1.0` | `1` |
| `nan(s)` | the value "not a number" | `? nan("")` | `nan` |
| `exp2(x)` | 2 to the power x | `? exp2(5.0)` | `32.0000000` |
| `expm1(x)` | `exp(x) - 1`, exact for small x | `? expm1(1.0)` | `1.7182818` |
| `log1p(x)` | `log(1 + x)`, exact for small x | `? log1p(1.0)` | `0.6931472` |
| `erf(x)` | the error function | `? erf(1.0)` | `0.8427008` |
| `erfc(x)` | 1 - erf(x) | `? erfc(1.0)` | `0.1572992` |
| `tgamma(x)` | the gamma function; `tgamma(n + 1)` is n factorial | `? tgamma(5.0)` | `24.0000000` |
| `lgamma(x)` | the logarithm of the gamma function | `? lgamma(5.0)` | `3.1780538` |

### Text

| Function | Gives | Example | Prints |
|---|---|---|---|
| `strlen(s)` | the number of characters in s | `? strlen("hello")` | `5` |
| `strcmp(s, t)` | below 0, 0 or above 0 as s sorts before, with or after t | `? strcmp("a", "b") < 0` | `1` |
| `strncmp(s, t, n)` | the same, on the first n characters | `? strncmp("abcd", "abxx", 2)` | `0` |
| `strcoll(s, t)` | as `strcmp`, in the order of the locale | `? strcoll("a", "a")` | `0` |
| `strspn(s, t)` | how many characters at the start of s are all in t | `? strspn("112abc", "123")` | `3` |
| `strcspn(s, t)` | how many come before the first that is in t | `? strcspn("name=value", "=")` | `4` |
| `atoi(s)` | the `int` written in s, or 0 | `? atoi("42 apples")` | `42` |
| `atol(s)` | the same as `atoi` here | `? atol("-7")` | `-7` |
| `atoll(s)` | the same as `atoi` here | `? atoll("99")` | `99` |
| `atof(s)` | the `real` written in s, or 0 | `? atof("2.75")` | `2.7500000` |
| `mblen(s, n)` | the bytes in the first character of s, looking at n | `? mblen("a", 1)` | `1` |
| `len(a)` | the size of an array; for text, its room and not its length | `? len("hello")` | `6` |

### Characters

These take a character's code, so write `isdigit(int(s[i]))`. The tests give 0 for no and some other
number for yes; compare with `!= 0`.

| Function | Gives | Example | Prints |
|---|---|---|---|
| `isalpha(c)` | a letter? | `? isalpha(int('a')) != 0` | `1` |
| `isdigit(c)` | a digit? | `? isdigit(int('7')) != 0` | `1` |
| `isalnum(c)` | a letter or a digit? | `? isalnum(int('_')) != 0` | `0` |
| `isxdigit(c)` | a hexadecimal digit? | `? isxdigit(int('F')) != 0` | `1` |
| `isupper(c)` | a capital? | `? isupper(int('a')) != 0` | `0` |
| `islower(c)` | a small letter? | `? islower(int('a')) != 0` | `1` |
| `isspace(c)` | a space, a tab or a new line? | `? isspace(int('\t')) != 0` | `1` |
| `isblank(c)` | a space or a tab? | `? isblank(int('\n')) != 0` | `0` |
| `ispunct(c)` | a punctuation mark? | `? ispunct(int('!')) != 0` | `1` |
| `isprint(c)` | printable, a space included? | `? isprint(int(' ')) != 0` | `1` |
| `isgraph(c)` | printable, a space not included? | `? isgraph(int(' ')) != 0` | `0` |
| `iscntrl(c)` | a control character? | `? iscntrl(10) != 0` | `1` |
| `toupper(c)` | the capital's code | `? char(toupper(int('a')))` | `A` |
| `tolower(c)` | the small letter's code | `? char(tolower(int('A')))` | `a` |

### The keyboard and the screen

| Call | Does |
|---|---|
| `getchar()` | reads one character typed, and gives its code; -1 at the end |
| `putchar(c)` | prints one character, with no space after it |
| `puts(s)` | prints s and ends the line |

```
uses getchar, putchar, isdigit

fun <int> = ask() {
  int n : 0
  int c : getchar()
  while c >= 0 & isdigit(c) != 0 {
    n : n * 10 + c - int('0')
    c : getchar()
  }
  return n
}

fun <> = main() {
  int a : ask()
  int b : ask()
  ? a "+" b "=" a + b
  for i < 3 {
    putchar(int('*'))
  }
  putchar(int('\n'))
}
```

Prints:

```
42 + 7 = 49
***
```

Here `42 7` was typed.

### Time and chance

| Call | Gives |
|---|---|
| `time()` | seconds since the start of 1970 |
| `clock()` | the time this program has used, in ticks; a tick's length depends on the machine |
| `difftime(n, m)` | n - m, as a `real` |
| `rand()` | a chance number, 0 or more |
| `srand(n)` | nothing: starts the chance numbers from n. The same n gives the same numbers |

```
uses rand, srand, time

fun <int> = die() {
  return rand() % 6 + 1
}

fun <> = main() {
  srand(time())
  int count[6]
  for i < 6000 {
    int face : die()
    count[face - 1] +: 1
  }
  int total : 0
  for i < 6 {
    total +: count[i]
  }
  ? "throws" total
}
```

Prints:

```
throws 6000
```

### The program and the system

| Call | Does |
|---|---|
| `exit(n)` | ends the program with status n |
| `_Exit(n)` | the same at once, without finishing what is still to be printed |
| `abort()` | ends the program at once, as a failure |
| `raise(n)` | sends the program signal number n, which usually ends it |
| `getenv(s, t)` | puts the environment variable named s into the text t; empty if there is none |
| `system(s)` | runs a command, and gives its status |
| `strerror(n, t)` | puts the message for error number n into the text t |
| `perror(s)` | prints s and the last error's message, on the error output |
| `setlocale(n, s, t)` | sets the locale s for category n, and puts its name into t |

What was printed just before `_Exit`, `abort` or `raise` may be lost. To stop after printing, use
`exit`.

`getenv`, `strerror` and `setlocale` give nothing back. They fill a text you pass them:

```
uses strerror

fun <> = main() {
  char message[80]
  strerror(2, message)
  ? message
}
```

Prints:

```
No such file or directory
```

### Rounding mode and floating-point flags

For specialists. The numbers they take and give are the C library's own for each machine.

| Call | Does |
|---|---|
| `fegetround()` | gives the rounding mode |
| `fesetround(n)` | sets it; gives 0 if it could |
| `fetestexcept(n)` | gives which of the flags in n are up |
| `feclearexcept(n)` | clears the flags in n |

### Not borrowable

A C function that needs a pointer, a function or an open list of arguments has no form in Shalimar.
Asking for one says why:

```
uses printf, malloc

fun <> = main() {
}
```

The compiler says:

```
borrow.shm:1:6: error: 'printf' takes a variable number of arguments, which Shalimar has no form for
    uses printf, malloc
         ^
borrow.shm:1:14: error: 'malloc' returns a pointer, which Shalimar has no type for
    uses printf, malloc
                 ^
```

---

## 14. The C6747

The same program can be built for TI's C6747 processor:

```bash
shalimar.exe --target=tms6747 hello.shm
```

This makes `hello.out`. `asm6x.exe` and `lnk6x.exe` must stand beside `shalimar.exe`. Run it in
GRIDE's simulator:

```bash
sim6747.exe --run hello.out
```

What is different there:

- **There are no files.** Calls to `open`, `create`, `read`, `write`, `close`, `writeall`,
  `readall`, `rename` and `remove` generate no code. Where the answer of one is used, it is -1. What
  you pass to it is not worked out, and `readall` leaves the table as it was. The compiler warns you
  once.
- **Five functions are missing**, and calling one is an error: `system`, `fegetround`, `fesetround`,
  `fetestexcept` and `feclearexcept`.

Everything else in this document works the same. Every example here that uses no files was run on both,
and printed the same.

---

## 15. The compiler's options

```
shalimar [options] <file> [library files]
```

| Option | Does |
|---|---|
| `-o <path>` | names the program, or what `-S` or `-c` writes |
| `-S` | stops at the assembly text; for a program that calls C or C++ the checked bridges are written with it, as below |
| `-c` | stops at the object file; refused for a program that calls C or C++, whose calls are checked as it is built |
| `-g` | tells a debugger the lines, functions and variables of the program; C and C++ sources given with it are then compiled with `-O0 -g` |
| `--debug` | links the runtime that can stop at a line, for GRIDE; see below |
| `--check` | checks the program, its calls to C and C++ too, and stops |
| `--ir` | prints the compiler's own intermediate code and stops |
| `--target=<name>` | `x86_64-windows`, `x86_64-linux`, `arm64-darwin` or `tms6747`; without it, this machine's |
| `--with=<path>` | compiles and adds a C or C++ source, or adds an object file or library |
| `--bridge` | prints the C++ written between the program and the C and C++ functions it declares, and stops |
| `--toolchain=<dir>` | where GRIDE's tools and libraries are, when not beside the compiler |
| `--runtime=<path>` | the runtime library for Linux or macOS, when not beside the compiler |
| `--version`, `--help` | prints the version, or these options, and stops |
| `-O0` `-O1` `-O2` | how much the compiler does for speed: nothing, the default; registers and the runtime's work in place; and loops and small functions as well. See below |
| `-masm=masm`, `--no-search`, `-nologo` | taken because GRIDE gives them, and change nothing: there is one spelling for masm, no search and no banner |

**The levels.** A program prints the same at every level, and is stopped by the same message, with the same line
and status, after the same output: the levels differ in time and size alone. At `-O0` every operation is a call into
the runtime and every value lives in the frame. At `-O1` arithmetic, comparison, conversion and the reading and writing
of elements are done in place, with their checks, and values are kept in registers; the program is both faster and
smaller, so `-O1` is also the level for size. `-O2` adds what costs room: a small function is written into its caller,
a loop tests after each turn, what a loop works out anew each turn without need is worked out once, and the check of a
loop's own counter against the array it counts through is made once before the loop. One thing may be seen: a frame is
smaller from `-O1` on, so a recursion that fills the stack at `-O0` may still have room. With `-g` or `--debug` the
program is compiled at `-O0` whatever level is named, so that every variable is in the frame where the debugger reads
it and every line can be stopped at. For `arm64-darwin` the level is taken and the program compiled one way.

**A program built with `-g`** can be stopped at any line and its variables read by lldb on macOS, gdb on Linux, cdb,
Visual Studio or GRIDE's gride-dbg on Windows, and GRIDE's sim6747 for the C6747. All but the last read variables as C
does. An array is there a pointer to its `count`, a word of the runtime's own, and its `data`, so that `w[2]` is read as
`w->data[2]`, and `grid[1][2]` as `grid->data[1]->data[2]`; sim6747 takes `grid[1][2]` itself. An `&` parameter shows the
caller's variable. On Windows the information goes into a `.pdb` beside the program, on macOS into a `.dSYM` folder, and
elsewhere into the program itself.

**A program built with `--debug`** runs as any other, unless `SHM_DEBUG=1` is set in its environment. Then it names its
files, waits, and takes GRIDE's commands on its input: `b` and `d` set and clear a stop at a file and line, `s`, `n` and
`o` go to the next line, over calls, and out of the function, `c` goes on, `w` says where it is and `q` ends it. What it
answers begins with `#` and goes to the error output. The runtime for it is `shmrtd.lib` on Windows, `shmrt6xd.lib` for the
C6747 and `lib/shmrt-<target>-debug.a` elsewhere; `make` and `tools/gride-toolchain.sh` build it with the other.

Without `-o` the result stands beside the source, under its name. Any other option is refused, never passed over.

The variables `SHALIMAR_AS` and `SHALIMAR_LD` may name the assembler and the linker for Windows and the C6747, by
their paths. Otherwise they and the other tools come from the folder named with `--toolchain`, or from beside the
compiler; only when none was named are they looked for on the `PATH`.

**`-S` for a program that calls C or C++.** GRIDE asks for assembly, and assembles and links by itself. The assembly
of such a program calls a bridge for each function declared with `uses`, and is nothing without them. So the target's
C++ compiler - GRIDE's `cpp11` for Windows and the C6747 - compiles every bridge first, which is the check, exactly as
in a whole build. If one is refused, or the compiler cannot be started, nothing is written and the status is 2. Otherwise
each bridge's assembly is written beside the program's, as `<output>.bridge<N><ending>`: for `-o prog.asm` they are
`prog.bridge0.asm`, `prog.bridge1.asm` and so on. The program's assembly begins with one comment line for each,
`; bridge prog.bridge0.asm`, and that list is what to go by: a file left by an earlier build with more bridges is not in
it. Each bridge file begins with a line that says the compiler wrote it, and only a file that begins so is ever
overwritten: another file of that name stops the build with nothing written. A program that calls no C or C++ gets
the same single file as before, byte for byte.

The bridges are separate files and not part of the program's assembly because each is a C++ translation unit of its
own, checked against its own header: every one carries the same inline functions of the C++ library and of the
user's headers, and the same local labels, which a linker merges between objects and which cannot stand twice in
one assembly file. Joined in one C++ source they would no longer be the calls that were checked.

Whoever links must then assemble the program and each bridge listed, compile the user's own C and C++ sources, and
link all of it with what a whole build links: for Windows `shmrt.lib` (or `shmrtd.lib`), then `grtstart.lib`,
`grtcompat.lib`, `grtcxx.lib`, `grtc.lib`, `grtwin.lib` and `kernel32.lib`; for the C6747 `shmrt6x.lib` (or
`shmrt6xd.lib`) and `rts6x.lib`, with `.c6xabi.exidx`, `.c6xabi.extab` and `.vm6747.eh` placed by the command file.
`tests/interface.py` takes these steps for every case. `vm6747` runs the program's and the bridges' assembly with the
runtime's once it has `std::set_terminate`, which the bridges call and it does not yet define.

On Linux and macOS the compiler starts each tool itself and hands it its words as they are, so no shell reads a
name. On Windows the tools still go through `cmd`, the one way GRIDE's runtime has to start a program; names are
quoted for it, a `%` included.

A build keeps its working files in a new folder of its own among the system's temporary ones, and removes them
afterwards. It writes the program and nothing else, but for `-g`, whose `.pdb` or `.dSYM` goes beside the program;
the map that `lnk6x` makes of every link stays among the working files.

A build that is told to stop - Ctrl+C, or on Linux and macOS the signals INT, TERM, HUP and PIPE - starts no further
tool, waits for the one that runs, removes its working folder and only then ends as the signal says. A build that is
killed outright cannot do so. Its folder holds a file `owner` that lists the working files and that the build kept
open, and locked, for as long as it ran; the next build that meets the folder sees that nobody holds the file any
more, removes the files listed, and the folder if that leaves it empty. A folder without such a file, a file that is
not listed, and the folder of a build still running are never touched.

The compiler ends with status 0 if all went well, 1 if the program has errors, and 2 for a wrong
command or a failed build. A program that stops with an error message ends with status 1.

---

## 16. Traps for the unwary

| You write | What happens | Write instead |
|---|---|---|
| `y = 5` | refused: `=` only compares | `y : 5` |
| `7 / 2` | 3: two `int`s divide to an `int` | `7. / 2.` |
| `int k : 2.7` | 2, without a word | `round` it, or use a `real` |
| `-2 ^ 2` | 4 | `-(2 ^ 2)` |
| `? x -1` | prints `x - 1`, one item | `? -1 x` |
| `if i < n & v[i] > 0` | works out `v[i]` even when i is too big | one `if` inside the other |
| `s : "ab"` then `s +: "cd"` | `s` stays `ab`: it has no more room | `char s[20] : "ab"` |
| `day[0] : "Wednesday"` in `char day[7][6]` | the row holds `Wedne`: it has no more room | `char day[7][10]` |
| `m[0] : m[1]` | the two rows become one | copy the elements |
| `? table` | the letters come out spaced apart | print row by row |
| `x = 0.3` with reals | seldom true | `abs(x - 0.3) < 1e-9` |
| `prec(2)` once | stays on for every later line | `prec(-1)` to go back |
| a file not closed | its end may be lost | `close(f)` |

---

## 17. Messages

The compiler shows the file, the line, the place in the line, and the line itself with a `^`:

```
fun <> = main() {
  int total : 5
  ? totl
}
```

The compiler says:

```
message.shm:3:5: error: Undefined variable 'totl'
      ? totl
        ^
```

An **error** means no program is made. A **warning** does not stop anything. The compiler goes on
after most errors, so one run can show several.

In this list, names and numbers in the messages stand for yours.

### Writing it down

| Message | What to do |
|---|---|
| `Unexpected 'x'` | something is missing or out of place just before here |
| `Unexpected '=' use ':'` | assign with `:` |
| `Program ends unfinished` | something is still open at the end, or missing |
| `Missing '{' to start block` / `Missing '}' to close block` | add the brace |
| `missing ')' to close the '(' at 3:7` | add it; line 3, place 7 is where it was opened |
| `'?' must start its line` | put `?` on a line of its own |
| `'x' must be inside a function` | only functions, globals, `uses` and `include` stand outside |
| `'break' outside a loop` | also `continue`; they belong in a loop |
| `A constant is written with '::' - like int N :: 5` | `const` is no longer used |
| `Unclosed string - add '"'` | text must end on the line it starts |
| `The text begins on the line after """` | start the text on the next line |
| `Unclosed text - add """ on a line of its own` | close it |
| `'\q' is not an escape` | use `\n \t \" \' \\` |
| `A char is one character between two ' - like 'a'` | for more than one, use `"` |
| `Malformed number '1.2.3'` | write the number properly |
| `'9999999999' is too big for int - add '.'` | make it a `real` |
| `'!' is not a command - use '??' or '!='` | there is no `!` alone |
| `Unexpected character 'x' (U+0445)` | often a letter from another alphabet that looks like an English one |
| `No '.size' - use .row, .col or .dim(n)` | use one of those |
| `'.row' is read-only` | sizes are only read; `a.row : 3` alone on a line says `Unexpected 'a'` |
| `'.dim' needs an axis, as .dim(0)` | say which dimension |
| `'uses' needs a library function's name, or a declaration` | name what you borrow |
| `a library function's name must follow the comma` | finish the list |
| `cannot read "file.shm"` | check the included file's name and folder |
| `'include' belongs outside every function` | move it out |
| `Nested more than 256 deep` | brackets, blocks or signs inside one another: divide the program |
| `An expression of more than 2000 operations - divide it` | work it out in several statements |

### Names

| Message | What to do |
|---|---|
| `Undefined variable 'x'` | check the spelling, or that its block has not ended |
| `'x' is a global declared later, on line 9` | move the global up |
| `Unknown function 'f'` | define it, borrow it with `uses`, or include its file |
| `Variable 'x' already defined` | use another name |
| `Function 'f' already defined (line 3)` | the same; two files with a `main()` give this too |
| `No main() function defined` | add one, or compile the file that has it |
| `main() takes no inputs` | leave its brackets empty |
| `'N' is a constant and cannot be assigned` | also "passed by reference" and "used as a loop counter" |
| `'pi' is a constant - declare it first if you want your own` | write `real pi : ...` |
| `'sin' is borrowed on line 1 - drop the borrow or use another name` | a borrowed name cannot be a variable |
| `'prec' is reserved for '? prec(n)'` | name your function otherwise |
| `'qsort' takes a function pointer, which Shalimar has no type for` | it cannot be borrowed |
| `'max' is Shalimar's own, not the runtime's` | borrow it with `uses`, without the `c.` |
| `'foo' is not a library function this compiler knows` | see [the library](#13-the-library) |
| `'getch' is now 'read'` | also `putch`, now `write` |

### Types and calls

| Message | What to do |
|---|---|
| `Cannot use char where int is required` | convert: `int(c)`, `char(n)`; nothing converts a whole array |
| `'+' does not apply to char` | use `int(c)` |
| `'-' does not apply to strings` | text only joins and compares |
| `'+' needs scalars, got int[] and int[]` | work on the elements, in a loop |
| `Condition cannot be char[]` | a condition is one value |
| `Loop counter cannot be char[]` | count with numbers |
| `'f' takes 2, got 1` | give the right number of arguments |
| `Argument 1 of 'f' needs a variable` | `&` wants something it can change |
| `Argument 1 of 'f' must be real[]` | types must match exactly for `&` and arrays |
| `'f' returns no value` | call it on a line of its own |
| `'f' returns 2 values, not 1` | `return` as many as the heading lists |
| `'f' returns 2, not 3` | take as many as it gives |
| `'f' can finish without a return` | `return` on every path |
| `len() needs an array, got int` / `'.row' needs an array, not int` | only arrays have sizes |
| `prec() needs an int, not real` | give a whole number |

### Calling C and C++ functions

The compiler for C++ gives these, naming the line of the declaration. The rest of its message is the
bridge, which `--bridge` prints.

| Message | What to do |
|---|---|
| `an int is declared, and what the function takes cannot hold every int` | the C function takes a `short` or `unsigned`: wrap it in one that takes `int` |
| `the function takes a pointer: say what counts it, as v[n]` | name the count: `v[n]: real` |
| `the function may write the text: say what counts its room, as s[n]` | the same, or `const char *` in C |
| `declared <>, and the function answers something` | declare the answer, which may be an error code |
| `Argument 1 of 'f' is a real where an int crosses: int(...) says that it is cut` | write `f(int(x))` |
| `'f' takes 1, got 2` | leave the count out of the call |
| `'n' counts another dimension already, and the two may differ` | two arrays need two counts |
| `'f' is already a function of this program; wrap the foreign one in a function of another name` | two functions, or two C++ overloads, have one name here: write a small C or C++ function around one |
| `'f' is borrowed from the library already; wrap the foreign one in a function of another name` | the same |
| `cannot find <f.h>` | the header must have the function's name: rename it, or write `f.h` that includes it |

### Arrays and tables

| Message | What to do |
|---|---|
| `'v': size must be 1 or more, got 0` / `size must be int, not real` | give a proper size |
| `'v': size is past the range of int` | the largest size is 2147483647 |
| `'v': [] needs a size, unless rows of text give it` | only a list of texts can size a table |
| `'N': a constant is a single value, not an array` | use an ordinary array |
| `Declare the array 'b' first` | only a list in braces, or text, can create one |
| `An all-blank literal cannot create 'z'` | declare it, so its type is known: [omitted entries](#omitted-entries) |
| `The rows of a list must be equally long: one has 3, another 1` | write each gap with its comma: [omitted entries](#omitted-entries) |
| `A list of 2 x 2 does not fill an array of 3 x 3: write every entry, or its comma` | the same |
| `An array of 2 cannot replace one of 3` | a row of numbers keeps its length: [rows](#rows-are-shared-not-copied) |
| `A row left out here has no length: write its commas` | no row beside it is written: `{, , }`, not a bare comma |
| `'x' is int, which a literal in braces cannot give` | `x` is not an array |
| `'v' is int[]` | what you assign must be the same kind of array |
| `'+:' needs a single value` / `'-:' does not apply to strings` | work on the elements |
| `int cannot be indexed` / `An index must be int, not real` | index arrays, with whole numbers |
| `Cannot convert an array` / `Axis must be int, not real` | convert the elements; use a whole number |
| `'readall' fills a table of text - declare one first, like char page[20][80]` | declare the table before it |
| `'readall' fills a table of text - page : readall(file)` | it must stand right after `:` |

### Warnings

| Message | Means |
|---|---|
| `'f' is never called` | perhaps a spelling mistake, or left over |
| `'x' hides a global` | in this function, `x` is the local one |
| `Loop never runs: 'i' starts at 10 and step 1 moves away from 1` | add `step -1` |
| `'+:' works in real here, and the int keeps only the whole part of the result` | an int is given a real; write `n : n + int(x)` if x was to be cut first |
| `'open' and every other file call is left out: the C6747 has no files` | [section 14](#14-the-c6747) |

`'system' is not in the C6747's runtime` is an error, for that target only.

### While the program runs

These begin `Error: line 12:` and stop the program. What it printed before stays.

| Message | Means |
|---|---|
| `Division by zero` | with `int`s; reals give `inf` |
| `int overflow in '+' - use real` | the answer is too large for an `int` |
| `Negative power needs reals` | write `2. ^ -1` |
| `Index 3 out of range 0...2` | outside the array |
| `Cannot convert 3000000000.0 to int` | too large for an `int` |
| `300 is not a char (0 to 255)` | too large for a `char` |
| `Step value cannot be zero` | the loop would never end |
| `Loop end out of range: inf` | also "start" and "step" |
| `Recursion too deep in 'f' (limit 128)` / `Call stack too deep (limit 1024)` | functions calling each other without end |
| `Stack full in 'f' - too many calls deep for what each holds` | the calls in progress have filled the stack: fewer deep, or shorter functions |
| `Stack too small for what main() holds` | `main()` alone is too long for the stack: move part of it into functions |
| `Out of memory` | an array too large |
| `Array size must be 1 or more, got 0` | a size worked out as the program ran |
| `lround: 3000000000 is past int's range` | the library function named gave a number too large for an `int` |
| `remove: No such file or directory` | the library function named could not do it, and why |
| `'f' wrote past the end of an array` | the C or C++ function did |
| `'f' threw: a side is negative` | the C++ function threw that exception |
| `Undefined variable 'g'` | a global used while it was still being made |

---

## 18. Limits, and what is not there

| | |
|---|---|
| `int` | -2147483648 to 2147483647 |
| `char` | 0 to 255 |
| `real` | about 15 to 16 digits, up to about 1.8e308 |
| Size of each dimension | 1 or more, as memory allows |
| Decimal places, `prec(n)` | 0 to 24 |
| Files open at once | 16 |
| Length of a file's name | 1023 characters |
| Calls deep, one function | 256 / (arguments + 1) |
| Calls deep, all functions | 1024 |
| The stack, which the calls in progress share | 8 megabytes on Windows, 1 megabyte on the C6747, or what the program is linked with; the user's limit elsewhere |
| The least stack a program can be linked with | 13 kilobytes on the C6747, 36 on Windows, 32 on Linux, and what its calls hold: 12 of them, 32 on Windows, are kept for the runtime's own calls |

### What the language does not have

| Not there | Instead |
|---|---|
| Comments of the `/* ... */` kind | `//` on each line |
| "Not", as `!` | compare with 0: `if done = 0` |
| `&` and `\|` that stop early, or work on bits | one `if` inside another |
| An array given back in `< >` | pass one in, and let the function [fill it](#what-a-function-is-given) |
| Leaving two loops at once | `return` from a function, or a variable that says when to stop |
| Structures, pointers, functions as values | arrays, and `&` inputs |
| Adding to the end of a file | read it, then write it again with the new part |

---

## 19. Whole programs

### Prime numbers

```
int LIMIT :: 50

fun <> = main() {
  int crossed[LIMIT + 1]
  for n : 2 to LIMIT {
    if crossed[n] != 0 { continue }
    ?? n
    for multiple : n * n to LIMIT step n {
      crossed[multiple] : 1
    }
  }
  ?
}
```

Prints:

```
2 3 5 7 11 13 17 19 23 29 31 37 41 43 47
```

### Sorting names

```
fun <> = sort(list[][]: char) {
  for i < list.row - 1 {
    for j : i + 1 to list.row - 1 {
      if list[j] < list[i] {
        swap : list[i]
        list[i] : list[j]
        list[j] : swap
      }
    }
  }
}

fun <> = main() {
  char city[][] : {"Lahore", "Karachi", "Quetta", "Islamabad", "Peshawar"}
  sort(city)
  for i < city.row {
    ? city[i]
  }
}
```

Prints:

```
Islamabad
Karachi
Lahore
Peshawar
Quetta
```

### Counting words

```
uses strlen

fun <int> = words(page[][]: char) {
  int count : 0
  for i < page.row {
    int inside : 0
    for j < strlen(page[i]) {
      if page[i][j] = ' ' {
        inside : 0
      } else if inside = 0 {
        inside : 1
        count +: 1
      }
    }
  }
  return count
}

fun <> = main() {
  char paragraph[][] : """
    Pakistan is a great nation.
    They are tolerant, hospitable,
    and peace loving people.
    """
  ? words(paragraph) "words"
}
```

Prints:

```
13 words
```

### Inverting a matrix

```
uses abs

fun <real> = invert(a[][]: real) {
  real det : 1.0
  for i < a.row {
    real pivot : a[i][i]
    if abs(pivot) < 1e-12 {
      return 0.0
    }
    det : det * pivot
    a[i][i] : 1.0
    for j < a.col {
      a[i][j] : a[i][j] / pivot
    }
    for k < a.row {
      if k != i {
        real factor : a[k][i]
        a[k][i] : 0.0
        for j < a.col {
          a[k][j] -: factor * a[i][j]
        }
      }
    }
  }
  return det
}

fun <> = main() {
  real m[3][3] : {{4., 1., 0.}, {1., 4., 1.}, {0., 1., 4.}}
  ? "determinant" prec(1) invert(m)
  ? prec(4) m
}
```

Prints:

```
determinant 56.0
 0.2679  -0.0714   0.0179
-0.0714   0.2857  -0.0714
 0.0179  -0.0714   0.2679
```

This short form does not swap rows, so it gives up, with 0, when it meets a zero on the diagonal.

---

## 20. Grammar

`{ x }` means any number of x, `[ x ]` means x or nothing, and `|` means or. What stands in quotes is
written as it is.

```
Program     = { Function | Declaration | Uses | Include }

Include     = 'include' Text                       alone on its line
Uses        = 'uses' Name { ',' Name }
            | 'uses' Foreign                       a function written in C or C++
Foreign     = Heading, where Name may be [ '::' ] Name { '::' Name },
              and brackets may hold a Name

Function    = 'fun' Heading Block
Heading     = '<' [ Type { ',' Type } ] '>' '=' Name '(' [ Input { ',' Input } ] ')'
Input       = [ '&' ] Name { '[' ']' } ':' Type
Type        = 'int' | 'real' | 'char'
Block       = '{' { Statement } '}'

Statement   = Declaration | Assignment | TakeSeveral | Call | Print
            | If | While | For | 'break' | 'continue' | Return

Declaration = Type Name { '[' [ Expression ] ']' } [ ( ':' | '::' ) Value ]
Assignment  = Name { '[' Expression ']' } ( ':' | '+:' | '-:' ) Value
TakeSeveral = '<' Name { ',' Name } '>' ':' Call
Value       = Expression | List | Lines
List        = '{' [ [ Value ] { ',' [ Value ] } ] '}'
Lines       = '"""' lines of text '"""'

Print       = ( '?' | '??' ) { Expression | 'prec' '(' Expression ')' }
                                                   first on its line, items on that line
If          = 'if' Expression Block { 'else' 'if' Expression Block } [ 'else' Block ]
While       = 'while' Expression Block
For         = 'for' Name '<' Expression [ 'step' Expression ] Block
            | 'for' Name ':' Expression 'to' Expression [ 'step' Expression ] Block
Return      = 'return' [ Expression | '(' Expression ',' Expression { ',' Expression } ')' ]

Expression  = And { '|' And }
And         = Compare { '&' Compare }
Compare     = Sum { ( '=' | '!=' | '<' | '>' | '<=' | '>=' ) Sum }
Sum         = Product { ( '+' | '-' ) Product }
Product     = Power { ( '*' | '/' | '%' ) Power }
Power       = Item [ '^' Power ]
Item        = '-' Item | Number | Character
            | ( Text | Name | Call | Convert | '(' Expression ')' ) { Part }
Part        = '[' Expression ']' | '.row' | '.col' | '.dim' '(' Expression ')'
Call        = [ 'c.' ] Name '(' [ Expression { ',' Expression } ] ')'
Convert     = Type '(' Expression ')'

Name        = ( letter | '_' ) { letter | digit | '_' }
Number      = digits [ '.' [ digits ] ] [ ( 'e' | 'E' ) [ '+' | '-' ] digits ]
Character   = "'" ( character | escape ) "'"
Text        = '"' { character | escape } '"'       on one line
escape      = '\n' | '\t' | '\"' | "\'" | '\\'
```

---

## 21. What is new since the legacy document

| Feature | Section |
|---|---|
| Characters in single quotes, `'a'`, and the escapes `\n \t \" \' \\` | [3](#characters) |
| `=` only compares, and no longer assigns | [4](#assigning) |
| Constants, `int N :: 256` | [4](#constants) |
| The same name in blocks side by side | [4](#where-a-name-can-be-seen) |
| Joining a character to text | [10](#joining) |
| Tables of text, `char day[7][10]` | [10](#tables-of-text) |
| Text of several lines, `"""`, and tables sized by their text | [10](#text-of-several-lines) |
| Files | [11](#11-files) |
| `include "file"` | [12](#include) |
| Every borrowable C function, where the legacy document listed 27 | [13](#13-the-library) |
| Your own functions written in C90 and C++11, checked against their headers | [12](#calling-c-and-c) |
| A whole row may be left out of a list | [9](#omitted-entries) |
| The keyboard, through `getchar` | [13](#the-keyboard-and-the-screen) |
| The C6747, with file calls left out | [14](#14-the-c6747) |

---

# Part II. The C and C++ interface

Shalimar calls functions that C90 or C++11 exports. [Section 12](#calling-c-and-c) shows it with four programs; this
part gives the design and every rule. Nothing here lets C or C++ call Shalimar. It is in `shalimar/interface`.

## 22. The idea

```
uses <real> = mean(v[n]: real)
uses <real> = geo::median(v[]: real)
```

The declaration says how Shalimar sees the function. Its header, `mean.h` or `median.h`, says how C or C++ sees
it. The compiler writes a small **bridge** between the two, in C++11, and the target's own compiler (`cpp11`)
compiles it against the real header.

So the C or C++ needs no change and knows nothing of Shalimar, and the two sides are checked against
each other by the one program that understands the header.

**The paramount rule:** a call that could be unsafe for any value does not compile. No value is checked
at run time, because none needs to be. What is left to run time is only what C or C++ does inside its
own code, which no declaration can show.

```bash
shalimar.exe stats.shm --with=stats.c
```

`--with` now takes C and C++ sources as well as objects and libraries. C sources are compiled by `c90`.

## 23. What was there before

| Where | What it has | Kept or changed |
|---|---|---|
| Compiler-Six, Compiler-Si | `uses <real> = f(a[]: real)` with `--with`: a plain call to that symbol | Gone: nothing checked it, and a wrong declaration gave a wrong answer in silence |
| Their `ARRAY-ABI.md` | An array crosses as one opaque pointer; only the runtime knows its layout | Kept: a bridge borrows elements through the runtime |
| Their `FOREIGN.md` | A generated C file was considered for `sin` and dropped, so that a program needs no C compiler | Still so for every program that declares no C or C++ |
| Same | Two outputs cannot cross | Kept: a function gives several answers through `&` arguments |
| c90, cpp11 | Nothing for Shalimar; both honour `#line` | Used, so that their messages name the Shalimar line |

So every declaration is checked, and no spelling mistake can turn the check off. A program that used the plain
call needs a header, and C that takes ordinary arrays.

## 24. The declaration

```
uses <output> = name(parameters)              C
uses <output> = [space]::name(parameters)     C++
```

- One function, one header, and the header has the function's name: `mean.h`, looked for beside the file that
  holds the declaration. The line never names a header.
- For a function whose header has another name, a header of one line includes that one: `strcmp.h` holds
  `#include <string.h>`.
- `::` says that the function is C++; a header cannot say it, since a `.h` may be either. The last part of the
  name is what the program calls. When the language is said wrongly the program does not link.
- `v[n]: real` says that the function takes `v` and then its count. **The program does not pass it:** it calls
  `mean(v)`, and the bridge reads the count off the array.
- A table gives both, rows and then columns: `a[r][c]: real`.
- A count that stands elsewhere is written there: `weighted(v[n]: int, times: int, n: int)`. No two parameters
  may have one name.
- Each count belongs to one dimension; two arrays that share a count could differ, so that is refused.
- One name is one function: a second `uses`, a `fun` or a borrowed library function of the same name is
  refused. Of two overloads, or two functions whose last names agree, one needs a small function around it. So
  does a template whose arguments must be written, `largest<int>`.

## 25. What crosses, and as what

Three types cross, `int`, `real` and `char`, and arrays of them. C and C++ have all three of their own.
No `bool`, enum, struct or class crosses, either way.

| Shalimar | C function's parameter | C++ function's parameter |
|---|---|---|
| `n: int` | `int`, `long`, `long long`, `double`: what holds every int | the same |
| `n: int` that counts an array | the same, and `unsigned`, `size_t`: a count is never negative | the same |
| `x: real` | `double`, `long double` | the same |
| `c: char` | `char`, `unsigned char`, and any whole-number type that holds 0 to 255 | the same |
| `&n: int`, `&x: real`, `&c: char` | `int *`, `double *`, `char *` | `int &`, `double &`, `char &`: reference to reference |
| `v[]: int`, `v[]: real` | - | `std::vector`, by value or `const &` |
| `v[n]: int`, `v[n]: real` | `int *`, `double *`, or to const | the same, or `std::vector` |
| `s[]: char` | `const char *`, always ended by a zero | the same, or `std::string` by value or `const &` |
| `s[n]: char` | `char *` too: `n` is its room | the same |
| `m[r][c]: real` | `double *const *`, a pointer to each row, or to const | the same, or `std::vector<std::vector<double>>` |
| `t[r][]: char` | `const char *const *` | the same, or `std::vector<std::string>` |
| `t[r][c]: char` | `char *const *` too | the same |

| Declared output | The function may answer |
|---|---|
| `<int>` | a whole-number type that int holds: `int`, `short`; not `unsigned` or `size_t` |
| `<real>` | `double`, `float`, and whole-number types up to 53 bits |
| `<char>` | `char`, `unsigned char` |
| `<>` | nothing at all: any answer, which may be an error code, must be declared |

Rules that follow:

1. **`&` means one value the function changes.** Where the function takes it by value or `const &`,
   the `&` is refused. In C++ a pointer is refused too: it may mean an array, or nothing at all.
2. **Numbers and text are not copied for a pointer.** C works on the array itself, so what it writes is
   seen, and an array passed twice is one array.
3. **A `std::vector` or `std::string` is a copy.** A function that takes one by non-const reference is
   refused, since its changes would be lost.
4. **A pointer or reference is good until the call returns.** C or C++ must not keep it.
5. **A table's rows may be changed, not exchanged:** `double **` is refused, `double *const *` is not.
   A column count is true only when all rows are equally long. Rows of numbers always are: the language
   refuses anything else. Rows of text may differ, where a braced list makes the table or `readall` fills
   it. Such a program is refused where it lends a table of text with a column count, and the message names
   the line. The C6747 has no `readall`, so there the same program may be accepted.
6. **An exception stops the program** with its `what()`, from C++ or from behind a C header.
7. **Overloads.** A number goes to the overload that takes exactly its type. Where that leaves a doubt
   the call is refused.
8. **A function that takes anything** - `printf` with its `...`, a template on any type - can be checked
   against nothing, and is refused.
9. **A real given for an int** is cut in Shalimar without a word. In a call to C or C++ it must be said:
   `int(x)`.
10. **A text in quotes, or one just joined, may be given only where the function cannot write.** Anywhere
    else it needs a variable.
11. **An answer by reference,** `const double &`, is answered by its value.
12. **Two arrays with one count,** `dot(const double *a, const double *b, int n)`, need a small function
    around them that takes a count for each.

## 26. The bridge

For `mean`, the compiler writes, with its checks (`--bridge` shows the whole):

```cpp
extern "C" {
#include <mean.h>
}
#line 1 "stats.shm"
extern "C" double shmx_mean(const ShmArray *shm_a0) {
    try {
        double *shm_p0 = reinterpret_cast<double *>(shm_lend(shm_a0));
        const auto shm_r = mean(List<double, true>{shm_p0, shm_a0}, Count<int>{shm_array_dim(shm_a0, 0)});
        shm_lend_end(shm_a0, "mean");
        return answerReal(shm_r);
    } catch (...) { ... }
}
```

- The program calls `shmx_mean`, whose convention the compiler already emits. No back end changes.
- `Int`, `Count`, `Real`, `Char`, `List` and the rest are objects that turn into the type the function
  takes. Only the conversions that lose nothing exist; each of the others holds a refusal and its reason.
- C goes through C++11 as well, because C90 converts numbers at a call in silence and has no way to be
  asked. A header that is not also C++ (a parameter called `new`, say) needs a small one that is.
- The header is named between angles and its folder is the only one given, so that no other header of
  that name is taken for it.
- After the header the bridge checks that no macro has changed a word it is written in: `#define double float`
  is refused.
- C90's `int f();` does not say what `f` takes, and C++ reads it as nothing. For a C function declared with
  no inputs, `c90` is asked to compile `f(0)`: when it does, the declaration is refused.
- `&x` arrives in the bridge as a C++ reference, never null and of one type. A `char` is its own byte, in a
  variable as in a text; nothing is copied. For C++ it goes on as a
  reference. For C the bridge takes its address at the last step.
- Every array has eight hidden bytes after its end. A text's begin with a zero, so C always finds the
  end; and `shm_lend_end` stops the program when they have been written over.
- One bridge for each function, so two headers never meet in one source.
- The library functions borrowed with a plain `uses name` need no bridge: they go to the runtime's own wrappers.

| Part | Work |
|---|---|
| `interface/Declarations` | counts, even rows of text, at most two dimensions, one function to a name |
| `interface/Bridge` | writes the bridge |
| `interface/Views` | the C++11 it begins with: the objects that turn into what a function takes |
| `interface/Foreign` | compiles the bridges and the sources that `--with` names |
| Parser, Ast | `::`, `v[n]` |
| Sema, IrGen, driver | ask the above; `--bridge` |
| Runtime | `Bridge.cpp`: lending, and the messages; `Array.cpp`: the hidden bytes |
| Package | `c90` and `cpp11` go beside the compiler |

## 27. What is refused, and what the program can still do wrong

**None of these compiles.** Each was tried on Windows and on the C6747.

| Mistake | |
|---|---|
| Wrong number of arguments; function not in the header; header not found | |
| An `int` for a `short`, `unsigned`, `size_t`, `bool` or `float`; a `real` for a `float` or a whole number | the type cannot hold every value |
| An `unsigned` or `size_t` answer declared `<int>`; an `int` answer declared `<char>`; an answer left out | the same |
| An array of the wrong kind; an array for a `bool` or a `void *` | |
| A pointer to numbers, or a `char *` that may be written, with no count | the function cannot know where to stop |
| One count for two arrays; a column count where rows may differ | the count may be wrong |
| A count passed by the program | only the array knows it |
| `int f();` in C | it does not say what it takes |
| A macro over a word of C++ | the checks themselves could change |
| `&` where the function cannot change the value; a C++ pointer for `&` | |
| `double **` | the function could exchange the rows |
| A vector or string taken by non-const reference | its changes would be lost |
| `...`, a template on any type, overloads that leave a doubt | nothing to check against |
| A `bool`, enum, struct or class, given or answered | none is a type of Shalimar's |

**What stops the program when it runs,** since only C or C++ does it, inside its own code:

| Fault | |
|---|---|
| It writes up to eight bytes past an array's or a row's end | found after the call |
| It throws an exception, through a `noexcept` function included | |

**What nothing catches:** reading past an end; writing before an array or far beyond it; keeping a
pointer after the call; `&n: int` given to a C function whose `int *` means a whole array; a declaration
that names the wrong parameter as the count, that forgets an `int` standing just after `v[n]`, which then gets the
count, or that leaves uncounted a `const char *` whose length the function takes; a C function that needs more stack than is left; and a C source that does not match its own header.

**Gaps that were in cpp11,** mended in it after 2.13: an unnamed `typedef enum { ... } Status` was `int` itself, so an
int passed for one; a function that takes a `std::vector` and three parameters or more was refused, and so was one
with the name of a template in the standard library, such as `hash`. An older cpp11 beside the compiler still has them:
use 2.14 or later.

## 28. What the interface leaves out

- C or C++ calling Shalimar: function pointers and callbacks.
- Structs, classes and raw pointers as values. An exported function that wraps them is the way in.
- `float *`, `short *`, `unsigned char *` and other element types: refused.
- `strlen` and the like, for their `size_t`: wrap one in a function that answers `int`, or use Shalimar's own.
- `void *`: it hides what it points to. Wrap the function in one that says.
- Arrays of three dimensions or more, and C's flat `double a[][3]`: use a one-dimensional array.
- Macros: they are not functions. Wrap one in a function.
- Overloads that differ only in how they take an array, `const double *` beside `std::vector`.

## 29. The tests of the interface

`tests/interface.py` builds everything for the machine it is on, Windows, Linux or macOS, and for the C6747, and runs what
builds. On Linux g++ compiles the C++, and on macOS clang, so a refusal is in their words, which `refused.txt` gives beside the others; and
`wchar_t` holds every int there, so the one declaration that turns on it is left out.

- `tests/interface/refused.txt`: declarations that must not compile, each with words the refusal must hold.
- `tests/interface/*.shm`: programs that must be refused, or must print what is recorded.
- `examples/interface`: the four examples of [section 12](#calling-c-and-c).

Where GRIDE's tools are found it then builds every case again as GRIDE does, for Windows and the C6747: the compiler
writes assembly with `-S`, and once more with `-S -g`, and the script assembles the program and each bridge its first
lines name, compiles the case's C and C++ sources with `c90` and `cpp11`, and links. The C6747's program must print
in `sim6747` what is recorded, and the Windows program must on Windows; elsewhere that one is only linked. A
declaration that must not compile must be refused by `-S` too, with no file left.

The functions of the tests stand together in `c.h`, `p.h`, `stats.h` and `shapes.h`; the runner writes the header
of each one's own name, which includes those, and removes it afterwards.

---

# Part III. The compiler

NewShalimar is on the design of cppparse (Compiler-Cpp98-Fable): the same layers and the same kind of intermediate
representation, in ISO C++14 as the rest of GRIDE's toolchain is.

## 30. Modules

Each field of the work has a folder in `shalimar`: `parser`, `sema`, `irgen`, `interface`, `optimizer` and `backend`. What they
share, and the files that start the program, stand in `shalimar` itself. The last column is the rule each part keeps
to; one include path serves all, and `tests/layers.py` checks the rule against every `#include`.

| Part | Files | Uses |
|---|---|---|
| Common | Source, Diag, Text, Tools, WorkFolder: diagnostics, numbers as text, files, a build's working files. Target: what is known of each machine. Toolchain: the programs that finish a build for it | - |
| Tree | Types, Ast | - |
| `parser` | Token, Lexer, Include, Parser: from the text to the tree | common, tree |
| `interface` | Calling C and C++: Declarations, Bridge, Views, Foreign; [Part II](#part-ii-the-c-and-c-interface) | common, tree |
| `sema` | Libraries: what a program takes from its library files. Library, Sema, SemaExpr, SemaStmt: the checks | common, tree, interface |
| IR | Ir: the intermediate representation. Flow: where a function's blocks lead, which block is passed on every way to another, what is alive where, its loops | common |
| `irgen` | IrGen, IrGenExpr, IrGenStmt: from the checked tree to the IR. Keeping: which arrays a function may give back when it returns, [section 31](#where-arrays-live) | common, IR, tree, sema, interface |
| `optimizer` | Stage 4, IR to IR. Optimizer: the passes in order. Known: what the runtime's functions do. Calls, Expand, Promote, Simplify, Lines, Inline, Loops: the passes, [section 31](#the-optimizer) | common, IR |
| `backend` | BackEnd, Lower: what the emitters share; one emitter for each target; Registers, X64Fast, Tms6747Fast: registers for an optimized function, and the emitters that use them; Debug, Dwarf, CodeView: what `-g` tells a debugger | common, IR |
| Driver | main, Build, Prelude: the command line | all of them |

No two files give one name to classes in their unnamed namespaces: GRIDE's cpp11 2.14 can let the linker merge the
members of such a pair. `tests/layers.py` refuses a pair in the sources, on every machine, and `tools/build-windows.sh`
runs it before it compiles.

The IR is the one thing the front and the back share: nothing after `irgen`
sees the syntax tree, and no emitter sees another. A new target is a row in
`Target.cpp`, a new file in `backend`, and its tools in `Toolchain.cpp`; a
switch that forgets it does not compile. The optimizer reads and writes the
IR alone; the one thing it asks of the target is how wide an address is.

## 31. The path of a program

```
source -> tokenize -> Parser -> Sema -> IrGen -> Optimizer -> Lower -> emitter -> .asm / .s
          Token       Ast       Ast with      IrFunction                          then the platform's
                                types and                                         assembler and linker,
                                symbols                                           with the shm runtime
```

At `-O0`, and with `-g` or `--debug`, the IR goes straight to `Lower` and to the emitter that works from the frame.
At `-O1` and `-O2` the optimizer comes between, and the emitter is the one that works in registers.

### Tree, types, IR and back ends

**Tree.** Two node types, `Expr` and `Stmt`, each with a kind and plain
fields, owned by an `Arena` - cppparse's way, in place of Six's class per node
and visitor. Sema writes types, symbols and conversions into the same tree.

**Types.** int, real, char and arrays of them; each exists once, so type
equality is pointer equality.

**IR.** cppparse's three-address form, cut to what Shalimar needs: functions
of basic blocks, each ending in a jump or a return; temporaries assigned once;
variables as frame slots. A value is an int, a 64-bit count, a real or an
address, the last as wide as the target makes it. Eighteen instructions: `const fconst bytes loadlocal
storelocal addrlocal loadglobal storeglobal addrglobal loadmem storemem stack sext trunc call
br condbr ret`. Arithmetic, comparison, conversion, arrays, text and printing
are calls into the runtime, as in Six - that is where the language's checks
live - so the IR that `irgen` makes has no arithmetic of its own. The optimizer has thirty instructions more, which
only it writes and only the emitters for registers read: `copy`; `add sub mul`, each with the block to go to when the
result is no int; `div rem and or`; the comparisons `eq ne lt gt le ge`, and `below`, which compares without sign and
so checks an index in one step; for reals `fadd fsub fmul fdiv fabs fsqrt fmax fmin toreal toint`; `address`, a base
with an index and a constant; `symbol`, the address of something of the runtime's; `stackptr`; `line`, which tells the
runtime the line reached; and `stop`, which ends a block that a call into the runtime never returns from. A `loadmem`
or `storemem` says what it reaches - an array's header, an element, a word of the runtime's, or anything - so that a
store to one does not make the optimizer forget what it knows of another. `stack` stands for the
sizes that only the back end knows, of the frames called and of the whole stack: `Lower` makes a constant of each, so
the IR is the same for every hosted target. Each instruction has the file and line of the statement it is made for, and
each function and the module name their variables, with type and slot, for the debug information. `--ir` prints it.

**Back ends.** `Lower` lays out each function's frame: eight bytes for every
slot, and above the slots as few places as the temporaries can share. One that is used only in its own block gives
its place back after its last use. An emitter writes the text for its target's calling
convention: the GNU assembler's for x86_64-linux, clang's for arm64-darwin, MASM for x86_64-windows,
TI's for tms6747. With `-g` it also notes each change of line, in the assembler's own directive, and where it placed each
function; the variables are then written after the code, as DWARF for Linux and macOS, as CodeView for GRIDE's masm, and
for asm6x as its `.dwtag` lines. On Windows every function says how it is unwound, with `-g` or without.
Every instruction works from the frame and back to it.

For an optimized module `Registers` gives each temporary a register: two that are alive together get two, the ones
most used get theirs first, one alive over a call gets a register the call keeps, and what is left without one has a
place in the frame. `X64Fast` writes x86-64 for Windows and Linux, one emitter with two calling conventions and two
spellings. `Tms6747Fast` writes for the C6747, on which a result may come cycles after its instruction and a branch
takes effect five cycles after it is issued. It keeps the cycle at which each register has its value; an instruction
is put in the earliest cycle, among those already written, where its operands are ready and nothing before it in the
program is disturbed, so the cycles a load or a real multiplication waits for are filled with what follows; a branch is
issued as early as its condition allows, beside another instruction where it can be; and what follows a conditional
branch, in the cycles before the machine knows whether to go, is made conditional itself where the other way must not
see it done. All its values are on side A of the machine. Both emitters unwind as the plain ones do.

### The optimizer

`optimize` in `Optimizer.cpp` runs the passes; each leaves a correct program, and `--ir` with a level prints what
they made.

| Pass | Level | Does |
|---|---|---|
| `Promote` | 1 | A variable whose address nobody takes leaves the frame for a temporary |
| `Expand` | 1 | A call into the runtime becomes instructions: arithmetic and its check, comparison, conversion, an element and the check of its index, the count of calls in progress and the check of the stack. Where the runtime would stop the program, a block apart tells it the line and calls it with the same arguments, or with ones known to fail the same way, and the runtime stops the program in its own words |
| `Simplify` | 1 | Copies followed, constants worked out, what was computed before on every way here taken from there, a test already made not made again, what nobody reads removed. A value made after a block may have been left is not known where it was left to |
| `Lines` | 1 | The runtime is told the line only where something before the next line could stop the program or ask for it |
| `Inline` | 2 | A function of the program that does not call itself, of at most 48 instructions, or 240 where it is called from one place, is written into its caller, as it stands after the passes before: its checks and its count of calls come with it |
| `Loops` | 2 | A loop is turned to test after each turn, behind one test before the first. What gives the same answer each turn is worked out once, in a block reached only when the loop runs; so is a check that the first turn makes before anything of the program can be seen. A loop's counter that is proved to stay inside the array it counts through is not checked, and a 64-bit counter that fits an int is counted in one |

Three things of the runtime are read and written in place, and are therefore data of its own with fixed names:
`shm_at`, the file and line reached; `shm_depth` and `shm_calls`, the calls in progress, in all and of each function
that calls itself; and `shm_stack_low`, the address below which the stack is full. `Calls` finds what each function
owes them: one that neither calls itself nor is called under one that does counts nothing.

What is never done: arithmetic on reals is never reordered or joined, a check is removed only where it is proved to
pass, and nothing the program prints, reads or writes changes its order.

## 32. The language against Compiler-Six

Shalimar here is Compiler-Six's language as its tests record it, with the extensions below. Part I says how
each is used; the last column names the cases in `tests/cases` that hold the finer points.

| Extension | Section | How it behaves inside | Cases |
|---|---|---|---|
| Characters `'a'`, and the escapes `\n \t \" \' \\` | [3](#characters) | | |
| A char joined to text with `+` and `+:` | [10](#joining) | `shm_text_from_char` in the runtime | |
| The same name in separate blocks | [4](#where-a-name-can-be-seen) | | |
| Entries and rows left out of a literal | [9](#omitted-entries) | An entry is a zero; a row is a row of zeros in the shape of the first row written. The literal's type comes from the first entry written in any row | `literal_blank_row_whole`, `literal_blank_rows` |
| An element's index worked out once | [5](#5-operators), [8](#8-functions) | In `+:` and `-:`, and when the element is passed by reference | `compound_once`, `ref_element_once` |
| `&n` is the caller's own variable | [8](#8-functions) | The address of the variable, global or element, not a copy written back. Only a `char` element, a byte in its array, travels in a scratch slot, and that only between Shalimar functions: C and C++ get the byte itself | `ref_alias` |
| `int N :: 5`, a constant | [4](#constants) | A single value that nothing can change | |
| Tables of text, `char day[7][10]` | [10](#tables-of-text) | A row keeps its declared room: what is assigned to it is copied in and cut, where a row of numbers is replaced and shared | `text_table_room` |
| Text of several lines, `"""` | [10](#text-of-several-lines) | What stands left of the closing quotes is margin, not text. The table takes its size from its text | |
| Files | [11](#11-files) | `shm_file_*` in the runtime; `writeall` and `readall` are written in Shalimar, in `Prelude.cpp`. On the C6747 the calls generate no code and answer -1 | |
| `include "file"` | [12](#include) | A file is taken once. A function of an included file that nothing calls draws no warning | |
| Calling C90 and C++11 | [12](#calling-c-and-c) | A checked bridge for each function: [Part II](#part-ii-the-c-and-c-interface) | `tests/interface` |

Not taken: `!` as "not", and `&` / `|` that stop early.

### Departures from Compiler-Six

Each has its case in `tests/cases`.

- `=` only compares. `y = 5` as a statement is refused with "Unexpected '=' use ':'"
  (`err_equals_assigns`), and `? t = s` prints the comparison, where Six prints
  an empty line and then assigns (`text_building`, whose third line is now `1`)
- `pi +: 1` is refused as `pi : 1` is (`err_constant_compound`)
- a literal whose first element is in error draws that error alone, not
  "An all-blank literal cannot create" as well (`err_literal_element`)
- an error in an `else if` condition is reported on its own line (`err_else_if_line`)
- a call that returns nothing is refused wherever a value is needed:
  "'f' returns no value" (`err_no_value`)
- `int x : {1, 2}` is refused; Six accepts it and then stops without a word
  while generating code (`err_literal_to_scalar`)

These change what a program prints without a word from the compiler, but for the first, which it warns of:

- `n -: 0.5`, where n is an int, is worked out in real and then cut: 6 becomes 5. Six cuts 0.5 to 0 first, and leaves 6
  (`compound_mixed`)
- `for t : 0.0 to 0.3 step 0.05` counts seven times, 0.3 included. Six adds the step up, passes the end by a rounding
  error, and counts six (`loop_real_end`)
- `a[tick()] +: 1` works the index out once. Six does it twice, and may write another element than it read (`compound_once`)
- an error in the running program names the line of the statement it is in. Six names that of the last function that
  returned (`line_after_call`)

### The runtime

Beside Compiler-Six's 107 functions:

| Functions | For |
|---|---|
| `shm_enter_frame`, `shm_stack_room` | the stack: a call that would pass its end is refused |
| `shm_line_back` | the right line after a call |
| `shm_text_from_char`, `shm_text_kept`, `shm_text_release` | a character as a text; a literal that is only read, made once; and a text made for one reader, given back after it |
| `shm_text_join` | the parts of `x : a + b + 'c'`, written one behind another into the text that takes them |
| `shm_array_release` | an array, with its rows, that nothing holds any more |
| `shm_array_expect`, `shm_array_like`, `shm_array_match` | the shapes of arrays: omitted entries, and what may replace what |
| `shm_ref_int`, `shm_ref_real`, `shm_ref_char` | an element passed with `&` |
| `shm_file_open`, `shm_file_create`, `shm_file_close`, `shm_file_getch`, `shm_file_putch` | files |
| `shm_lend`, `shm_lend_rows`, `shm_lend_end`, `shm_lend_rows_end`, `shm_foreign_threw` | the bridges to C and C++, in `Bridge.cpp`; eight hidden bytes after every array show a write past its end |

`shm_loop_real_run` is the one that changed: it includes an end that a whole number of steps reaches.

### Where arrays live

An array is one block: its header, its elements, and eight bytes that show a write past its end. One given back
waits on a list for the next of its size, up to 4 KB; a larger one goes back to the heap.

A function gives back the arrays it made when it returns, and one made in a loop is given back when its declaration
is reached again. Rows of numbers are shared, so an array may outlive its name, and `Keeping` finds those that may. Such an
array is left alone:

- one assigned to a row, or standing as a row in a list in braces that a new name takes;
- a table that had a row replaced, or one of whose rows is itself left alone;
- one given to a function that may keep it by these same rules, or to a C function called without a bridge.

This holds at every level, `-O0` included. Globals are never given back, and nothing is when the program is stopped.
Built with `SHM_SCRAP`, the runtime spoils what is given back and never uses it again, so that a program which still
reads it cannot print what it should: a check for whoever changes these rules.

## 33. Stages

Each stage ends with its exit test and a review before the next begins.

| Stage | Builds | Exit test |
|---|---|---|
| 1 | Common, parser, sema, driver (check only) | Every case draws Six's diagnostics and verdict |
| 2 | Ir, IrGen, Lower, the x86_64-linux emitter, the runtime | Every accepted case prints its recorded output on Linux |
| 3 | The x86_64-windows and tms6747 emitters; the build through GRIDE's toolchain; `include`; `--with` | The cases run on the C6747 in sim6747; on Windows they link and run. Met: see [section 35](#35-the-gate-and-the-last-results) |
| 4 | The optimizer, `Registers`, and the emitters for registers on x86_64 and the C6747 | Every suite again at every level; `-O0` writes what it wrote before, byte for byte; programs made by chance print the same at every level. Met: see [section 35](#35-the-gate-and-the-last-results) |

## 34. What the compiler leaves out

- The search of a folder's other files for a function: `include` says where
  a function comes from, which the search made the compiler guess.

## 35. The gate, and the last results

`sh tests/gate.sh <RTS6x> <toolchain>` runs, in order: the ISO C++14 build;
the same sources through clang; what each part includes;
the suite of the machine it is on, Linux or macOS (diagnostics, then every sound program built and run); the suites of the
table below; the
cases and examples through GRIDE's toolchain (run in sim6747, linked for
Windows); and the compiler itself built for Windows by GRIDE's cpp11, masm and
link. `tools/gride-toolchain.sh` builds that toolchain from GRIDE's sources.
On a Windows machine, `python tests/windows.py <package folder>` builds and runs
every case there.

| Suite | Holds |
|---|---|
| `tests/layers.py` | which part of the compiler includes which, and that no class name is local to two files, [section 30](#30-modules) |
| `tests/driver.py` | the options, the files written, and the status the compiler ends with |
| `tests/sizes.py` | the lines and frame bytes of each case, against `tests/sizes.txt`; `--record` keeps new ones |
| `tests/optimized.py` | the assembly `-O1` and `-O2` make of the kernels and the examples without matrices, for Linux, Windows and the C6747, against `tests/optimized.txt`: what is done for the matrix types leaves it as it is |
| `tests/debug.py` | `-g`, by reading a program's variables under each debugger found; `--debug`, by GRIDE's conversation |
| `tests/stack.py` | a program that is given less stack than usual stops with a message |
| `tests/levels.py` | every case and example built and run at `-O0`, `-O1` and `-O2`, on this machine or with `--target=tms6747` in sim6747; a case that only fills the stack is counted apart where a higher level leaves it room |
| `tests/chance.py` | programs made by chance - arithmetic at the edges of int, special reals, arrays, text, loops, calls - must print the same, or be stopped the same, at every level; with `--against`, the same as another compiler's |
| `tests/small.py` | small programs, each for a fault that was mended: what each prints at every level, and the most memory it may take; on Linux and macOS |
| `tests/loops.py` | the shape of loops at `-O2`: no jump inside that the loop does not need |
| `tests/pairs.py` | the C6747's registers for reals: a function holding six reals at once has no frame |
| `speed/speed.py` | the time of twelve kernels at each level, against the same programs turned into C by `c2s` and compiled by `cl /O2`, `gcc -O2`, TI's `cl6x -O2` and GRIDE's `c90 -O2`; for the C6747 in cycles, sim6747's or, with `--ti`, those of TI's cycle-accurate simulator |

`python tests/files.py <package folder>` builds a program where the user has files of the same name, and checks
that each is left as it was, a `.map` among them, and that no tool says anything of a build that succeeds. It
then stops one build and kills another: the first must clear its working folder itself, the next build must clear
the second's, and neither may touch a running build's files or a file that is not the compiler's.

The gate does not run the tests of the C and C++ interface; `tests/interface.py` does, as in
[section 29](#29-the-tests-of-the-interface).

### Stage 4, 27 December 2026

The checks of the optimizer, with the compiler built by Visual C++ on Windows and by g++ on Linux, and the
runtime libraries built from `runtime` by GRIDE's cpp11:

| Check | Where | Result |
|---|---|---|
| `-S` of every sound case and example, four targets, with `-g` and without, at `-O0`, against the compiler before the optimizer | Windows | 920 listings, 0 differ |
| Every case and example at `-O0`, `-O1`, `-O2` (`tests/levels.py`) | Windows; Linux | 114 passed, 0 failed, and `stack_full` with room at the higher levels; the same on both |
| The same for the C6747, in sim6747 | Windows; Linux | 109 passed, 0 failed, and `stack_full` as above; the same on both |
| Programs made by chance (`tests/chance.py`), x86_64 | Windows; Linux | 200 programs in two runs, 0 differing; 200 programs, 0 differing |
| Programs made by chance, the C6747 | Windows; Linux | 120 programs in two runs, 0 differing; 120 programs, 0 differing |
| Every case, built and run (`tests/windows.py`) | Windows | 182 passed, 0 failed |
| C and C++ interface, for Windows and the C6747 | Windows | 418 passed, 0 failed |
| Debugging, stack, sizes, the user's files | Windows | 20, 4, 80 and all checks, 0 faults |
| Options (`tests/driver.py`, with the levels checked as they now are), parts | Windows | 71 checks and 170 includes, 0 faults |

About half of the programs made by chance are stopped by the runtime - an int too large, a division by nothing, an
index outside its array - and must then be stopped at every level by the same message at the same line.

**Speed.** Twelve kernels in `speed/kernels`, each also turned into C by `c2s` and compiled three ways: as `c2s`
writes it, whose helpers check an int through a double; *checked*, with the same checks made in 64 bits, which is
the fair yardstick; and *plain*, with no check, which no Shalimar program may be. The C has no check of an index,
no count of calls, and keeps its arrays in one piece on the stack. The numbers are ratios of time, Shalimar at `-O2`
over the other; below 1.00 Shalimar is the faster. The last line is the geometric mean.

| Kernel | Windows: over `-O0` | over checked, `cl /O2` | over checked, c90 `-O2` | C6747, TI's simulator: over `-O1` | over checked, cl6x 7.4.4 `-O2` | over plain, cl6x 7.4.4 |
|---|---|---|---|---|---|---|
| arrays | 0.05 | 2.31 | 0.77 | 0.92 | 0.92 | 0.92 |
| fib | 0.04 | 1.18 | 0.93 | 1.00 | 1.67 | 3.21 |
| gauss | 0.02 | 1.40 | 1.00 | 0.74 | 2.90 | 3.13 |
| loops | 0.11 | 1.11 | 0.46 | 1.00 | 0.20 | 0.50 |
| mandel | 0.03 | 1.12 | 0.90 | 0.90 | 0.93 | 4.20 |
| matmul | 0.02 | 1.41 | 0.92 | 0.54 | 2.85 | 3.43 |
| prime | 0.05 | 1.00 | 0.72 | 0.89 | 0.95 | 1.01 |
| queens | 0.05 | 1.26 | 1.11 | 0.78 | 3.75 | 4.20 |
| scan | 0.02 | 1.13 | 0.47 | 0.80 | 0.56 | 1.60 |
| sieve | 0.02 | 0.99 | 0.42 | 0.59 | 0.33 | 1.19 |
| sort | 0.04 | 1.29 | 0.61 | 1.03 | 0.75 | 1.88 |
| text | 0.19 | 2.44 | 1.61 | 0.98 | 4.01 | 4.70 |
| all | 0.04 | 1.33 | 0.77 | 0.83 | 1.13 | 2.03 |

On Windows a program at `-O2` takes a twenty-fifth of the time it took, and a third more than checked C from Visual
C++. On Linux, on a machine that others were using, it takes 0.16 of the time at `-O0` and 1.58 of checked C from
`gcc -O2`. For the C6747 the cycles are those of TI's cycle-accurate simulator for the whole program, from CCS 5.5;
sim6747 counts 0.09 of the cycles of `-O0` at `-O2`. cl6x 8.2.2 gives 1.15 and 2.16 where 7.4.4 gives 1.13 and
2.03. In lines of assembly the twelve kernels are 10022 at `-O0`, 5192 at `-O1` and 6195 at `-O2` for Windows, and
23904, 8658 and 9968 for the C6747.

These were taken before arrays were one block each and texts were joined in place. What is left to gain is not in
the passes above. `matmul`, `queens` and `gauss` pay for arrays of arrays, a row being
reached through its own header each time; and on the C6747 a call counts itself in, and the emitter writes one
instruction a cycle on one side of the machine, where TI's compiler fills both sides and overlaps the turns of a loop.

The last runs, 26 December 2026, with GRIDE's cpp11 2.14:

| Suite | Where | Result |
|---|---|---|
| Every case, built and run | Windows | 182 passed, 0 failed |
| C and C++ interface, for Windows and the C6747 | Windows | 190 passed, 0 failed |
| Options, parts, sizes, debugging, stack, the user's files | Windows | 0 faults |
| Every case, built and run | macOS, arm64 | 181 cases, 0 failed |
| Every case and example on the C6747 | macOS | Of 181, 66 hold errors and are refused; the other 115, and the one that calls C, are correct in `sim6747` |
| C and C++ interface | macOS | 189 passed, 0 failed |
| Options, parts, sizes, debugging, stack, the user's files | macOS | 0 faults |

The runs on Windows and the native runs on macOS are from before three changes: the bridges that `-S` writes, the starting of
tools without a shell, and the clearing of a stopped build's folder. After them only these were run, on macOS:

| Suite | Result |
|---|---|
| Every case and example on the C6747 | as above; 116 linked for Windows |
| C and C++ interface on the C6747, and by GRIDE's own steps for it and for Windows, where the programs are linked and not run | 323 passed, 0 failed |
| Options, parts, sizes; debugging and stack on the C6747 | 0 faults |

Linux was not run: its assembly and debug information were only checked with clang and dwarfdump on macOS.
