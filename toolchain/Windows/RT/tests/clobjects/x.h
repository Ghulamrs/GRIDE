// The full-scale audit of 2026-12-16's w3\cxxabi (C20), unchanged but for this line.
#ifndef X_H
#define X_H
namespace geo {
struct Vec { double x, y; Vec() : x(0), y(0) {} Vec(double a, double b) : x(a), y(b) {} Vec operator+(const Vec &o) const; double dot(const Vec &o) const; };
struct Pod { int a; short b; };
class Shape { public: virtual ~Shape(); virtual double area() const = 0; virtual const char *name() const; int id; static int count; Shape(); };
class Rect : public Shape { public: double w, h; Rect(double w, double h); double area() const; const char *name() const; };
struct Base1 { virtual int f1(); int a; Base1(); virtual ~Base1(); }; struct Base2 { virtual int f2(); int b; Base2(); virtual ~Base2(); };
struct Multi : Base1, Base2 { int c; Multi(); int f1(); int f2(); virtual int f3(); };
int over(int); int over(double); int over(const char *); int over(int, long long, unsigned char &); int over(Vec); int over(const Pod &); int over(Pod *, int (*)(int));
Vec make(double a, double b); Pod makePod(int a); Shape *create(double w, double h); int use(Shape &s); int useMulti(Base2 *b);
template <class T> T twice(T v) { return v + v; }
long long big(long long a, unsigned long long b); bool flag(bool b, char c, signed char sc, unsigned short us, wchar_t w, float f, long double ld, long l, unsigned long ul);
extern int gcount; extern const int gconst;
enum Color { Red, Green = 5 }; Color next(Color c);
int cbcall(int (*f)(Vec, int), const Vec &v);
}
int callbackMain(geo::Vec v, int k);
struct MainShape : geo::Shape { double area() const; const char *name() const; };
#endif
