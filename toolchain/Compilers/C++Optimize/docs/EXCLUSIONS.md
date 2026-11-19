# cpp11: what it does not yet do of ISO C++11

The banner says what cpp11 claims; this file says where the claim stops. Each item names the clause it
falls short of. The conformance suite (`tests/conformance`) and the library census (`tests/conformance/library`)
measure the rest.

What is implementation-defined - the locale names, the character sets, the freestanding C6747's headers,
the limits - is in IMPLEMENTATION-DEFINED.md, not here.

**The text that is meant** is ISO/IEC 14882:2011 as published, read with the resolutions of the Core and
Library issues that clang applies to a program compiled as `-std=c++11` - defect reports against C++11, not
the changes of C++14. That is how the suite's cases were judged (clang++ 22.1, `-std=c++11 -pedantic-errors`,
on cpp11's own headers), so where the published text and a resolved issue differ, the issue's answer is the
one cpp11 is measured against; CWG 1591 (deduction from a braced list to an array) is one such.

## Library

- **On the C6747, whose runtime is RTS6x**, one of what [compliance]/3 asks of a freestanding implementation
  is missing: `<typeinfo>`'s `bad_typeid` is not thrown: `typeid(*p)` with a null `p` reads address 0 instead
  ([expr.typeid]/2), because the compiler writes no test of the pointer for this target yet (`hasBadTypeid` in
  `Tms6747.h`). It was left so while it could not be checked whether TI's own runtime, which a build may link
  in RTS6x's place, has `__cxa_bad_typeid`; it has (CCS 7.4's rts6740, asked on 2026-11-18: TI's cl6x calls
  it, and the program catches `std::bad_typeid`), so the test is the compiler's to write next. (`bad_cast` is
  thrown since RTS6x 1.3, which has `__cxa_bad_cast`, and
  `__cxa_bad_typeid` is in it too, for the day the test is written; `quick_exit` and `at_quick_exit` are there
  since RTS6x 1.4, `_Exit` since before; `<exception>`'s `exception_ptr`, `current_exception` and
  `rethrow_exception` since RTS6x 1.6, whose exception objects are counted - until then a program naming them
  did not link.)
- **A violated `throw(T...)` list or `noexcept` on x86_64-linux and arm64-darwin has not been run**
  ([except.unexpected], [except.terminate]). On x86_64-windows both are met, and on the C6747 since cpp11 1.71
  and RTS6x 1.5: `std::unexpected`'s handler is called once the function's objects are destroyed, what it throws
  is measured against the list (and becomes `std::bad_exception` where the list has it), and a violated
  `noexcept` calls `std::terminate`, whose handler the program may have set.
- **A pointer caught by reference on the Itanium targets refers to a copy** of the pointer the runtime hands
  back, not to the exception object ([except.handle]/17): `catch (int *&p) { p = 0; throw; }` rethrows the
  original. The Microsoft runtime hands over the object itself.
- **On the C6747 a `thread_local` object has static storage** (IMPLEMENTATION-DEFINED.md), so its address is
  taken as a template argument there, which [temp.arg.nontype]/1 does not allow (r1n10 of the suite).
- **A map's element made in place from an rvalue key that is a pair holding a `std::string` does not link**
  ([map.access]/5, [pairs.pair]/14): `std::map<std::pair<std::string, int>, V> m; m[std::make_pair(s, 1)]`, and
  the same `pair<const K, V>(piecewise_construct, forward_as_tuple(std::move(k)), tuple<>())` written out. The
  key is made through `pair<const std::string, int>`'s converting constructor, which is called and not written
  out, so the linker names it as unresolved; nothing is compiled wrongly in silence. A key of scalars or of a
  vector (`pair<int, std::vector<long> >`) is made and ordered rightly (the suite's mk01), and so is any pair key
  that is named (`m[k]`) - but one use of `operator[]` with an rvalue key anywhere in a file brings the rvalue
  form in for every map the file indexes. Found on 2026-11-19, once 1.73's `<tuple>` let such a program be
  compiled at all. The fault is the compiler's and is not yet found: the same member made from the same rvalue
  outside `pair<const T1, T2>`'s piecewise constructor, a pack expanded in the initializer or not, links and moves.

## Language

- **On x86_64-linux, a `long double` literal a `double` cannot hold exactly is refused** ([lex.fcon]): `0.1L`,
  `LDBL_MAX`. The compiler carries a floating constant in a double, so that every build machine reads the same
  number, and x87's 64-bit significand holds more than that.
- **A template name out of reach inside a template's own definition** is not refused, since a template's text is
  read when it is instantiated ([temp.res]); outside a template it is.
- **Itanium's `Tn` mangling prefix** for a function template whose parameter type depends on another is not
  produced (clang 17's mangling; [temp.over.link] is met, the names differ from clang's).
