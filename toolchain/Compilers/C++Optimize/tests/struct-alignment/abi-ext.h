// cpp11 2.19, the struct layout against the oracles (docs\reviews\struct-alignment-study-2026-12-31.md): the C++ part
// of the probe set - alignas, empty classes and bases, vptrs and virtual bases, alone and under #pragma pack - read
// after the C part (Compiler-Ci\tests\cases\abi41.h) by abi.cpp, abi-static.cpp.
struct alignas(16) X1 { char c; };
struct X2 { char c; alignas(8) char d; char e; };
struct X3 { char c; X1 x; char d; };
struct X4 { alignas(4) char a; alignas(2) char b; };
struct XE { };
struct X5 { XE e; int i; };
struct X6 : XE { int i; };
struct X7 { XE a; XE b; char c; };
struct XB { int i; char c; };
struct X8 : XB { char d; };
struct XNB { XNB(); int i; char c; };
struct X9 : XNB { char d; };
struct X10 { virtual void f() { } char c; };
struct X11 { virtual void f() { } double d; };
struct X12 : X10 { int i; };
struct X13 { char c; wchar_t w; };
struct X14 { char c; bool b; int i; };
struct X15 { bool a : 1; bool b : 1; char z; };
struct X16 { char c; union { int i; char d; }; char e; };
struct X19 { char c; long long ll; };
struct X20 { char c; int XB::*pm; };
enum XS : char { XS_A };
enum class XL : long long { A };
struct X21 { XS s; XL l; XS t; };
struct X22 { char c; alignas(32) int i; };
struct X23 { XB b; char c; };
struct X24 { unsigned a : 3; alignas(4) char c; unsigned b : 3; char z; };
struct X25 { char c; double d; X25(); };
struct X26 : X25 { char e; };
struct X27 { alignas(double) char c; char e; };
struct V1 { virtual void f() { } alignas(16) char c; };
struct V6 { virtual void f() { } char c; };
struct V7 { virtual void f() { } X1 x; };
struct V3 : virtual XB { char d; };
struct V10 : virtual XB { virtual void f() { } char d; };
struct V11 : virtual XB { alignas(16) char d; };
struct VP { virtual void f() { } int i; };
struct V12 : V6 { alignas(16) char d; };
#ifndef PROBE_NO_PACK
#pragma pack(1)
struct Y1 { char c; alignas(8) int i; char e; };
struct Y2 { char c; X1 x; char e; };
struct Y3 { virtual void f() { } char c; double d; };
struct Y4 : XB { char d; double e; };
struct alignas(8) Y5 { char c; int i; };
struct Y6 { char c; Y5 y; char e; };
struct V2_1 { virtual void f() { } char c; };
struct V3_1 : virtual XB { char d; };
struct V5_1 : VP { char c; };
struct V8_1 { virtual void f() { } alignas(16) char c; };
struct V9_1 : virtual XB { virtual void f() { } char d; double e; };
struct V13_1 : virtual VP { char c; };
#pragma pack(2)
struct V2_2 { virtual void f() { } char c; };
struct V3_2 : virtual XB { char d; };
struct V9_2 : virtual XB { virtual void f() { } char d; double e; };
#pragma pack(4)
struct V2_4 { virtual void f() { } char c; };
struct V4_4 { virtual void f() { } double d; };
struct V3_4 : virtual XB { char d; };
struct V9_4 : virtual XB { virtual void f() { } char d; double e; };
#pragma pack(2)
#pragma pack(2)
struct Y8 { char c; alignas(8) double d; char e; };
struct Y9 { char c; X1 x; char e; };
#pragma pack()
#endif
