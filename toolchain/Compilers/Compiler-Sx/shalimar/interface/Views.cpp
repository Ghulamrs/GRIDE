// Views.cpp - 2026-12-25 - G. R. Akhtar
// A Shalimar argument goes over as a type that turns into what the function takes only when
// nothing can be lost, whatever the value: anything else does not compile.
// ISO C++14.
#include "Views.h"

namespace shalimar {

const char* const kViews = R"cpp(#include <exception>
#include <limits>
#include <string>
#include <type_traits>
#include <utility>
#include <vector>
struct ShmArray;
extern "C" {
void *shm_lend(const ShmArray *);
void shm_lend_end(const ShmArray *, const char *);
void **shm_lend_rows(const ShmArray *);
void shm_lend_rows_end(const ShmArray *, void **, const char *);
int shm_array_dim(const ShmArray *, int);
ShmArray *shm_get_ref(const ShmArray *, int);
void shm_foreign_threw(const char *, const char *);
}
namespace shalimar_bridge {
template <class T> struct Int {
    int value;
    int exact() const { return value; }
    operator int() const { return value; }
    operator long() const { return value; }
    operator long long() const { return value; }
    operator double() const { return value; }
    operator long double() const { return value; }
    operator bool() const { static_assert(sizeof(T) == 0, "an int is declared, and what the function takes cannot hold every int"); return 0; }
    operator char() const { static_assert(sizeof(T) == 0, "an int is declared, and what the function takes cannot hold every int"); return 0; }
    operator signed char() const { static_assert(sizeof(T) == 0, "an int is declared, and what the function takes cannot hold every int"); return 0; }
    operator unsigned char() const { static_assert(sizeof(T) == 0, "an int is declared, and what the function takes cannot hold every int"); return 0; }
    operator short() const { static_assert(sizeof(T) == 0, "an int is declared, and what the function takes cannot hold every int"); return 0; }
    operator unsigned short() const { static_assert(sizeof(T) == 0, "an int is declared, and what the function takes cannot hold every int"); return 0; }
    operator unsigned() const { static_assert(sizeof(T) == 0, "an int is declared, and what the function takes cannot hold every int"); return 0; }
    operator unsigned long() const { static_assert(sizeof(T) == 0, "an int is declared, and what the function takes cannot hold every int"); return 0; }
    operator unsigned long long() const { static_assert(sizeof(T) == 0, "an int is declared, and what the function takes cannot hold every int"); return 0; }
    operator float() const { static_assert(sizeof(T) == 0, "an int is declared, and what the function takes cannot hold every int"); return 0; }
};
template <class T> struct Count {
    int value;
    int exact() const { return value; }
    operator int() const { return value; }
    operator unsigned() const { return value; }
    operator long() const { return value; }
    operator unsigned long() const { return value; }
    operator long long() const { return value; }
    operator unsigned long long() const { return value; }
    operator bool() const { static_assert(sizeof(T) == 0, "a count is declared, and what the function takes cannot hold every count"); return 0; }
    operator char() const { static_assert(sizeof(T) == 0, "a count is declared, and what the function takes cannot hold every count"); return 0; }
    operator signed char() const { static_assert(sizeof(T) == 0, "a count is declared, and what the function takes cannot hold every count"); return 0; }
    operator unsigned char() const { static_assert(sizeof(T) == 0, "a count is declared, and what the function takes cannot hold every count"); return 0; }
    operator short() const { static_assert(sizeof(T) == 0, "a count is declared, and what the function takes cannot hold every count"); return 0; }
    operator unsigned short() const { static_assert(sizeof(T) == 0, "a count is declared, and what the function takes cannot hold every count"); return 0; }
    operator float() const { static_assert(sizeof(T) == 0, "a count is declared, and what the function takes cannot hold every count"); return 0; }
    operator double() const { static_assert(sizeof(T) == 0, "a count is declared, and what the function takes cannot hold every count"); return 0; }
    operator long double() const { static_assert(sizeof(T) == 0, "a count is declared, and what the function takes cannot hold every count"); return 0; }
};
template <class T> struct Real {
    double value;
    double exact() const { return value; }
    operator double() const { return value; }
    operator long double() const { return value; }
    operator float() const { static_assert(sizeof(T) == 0, "a real is declared, and float cannot hold every real"); return 0; }
    operator bool() const { static_assert(sizeof(T) == 0, "a real is declared where the function takes a whole number"); return 0; }
    operator char() const { static_assert(sizeof(T) == 0, "a real is declared where the function takes a whole number"); return 0; }
    operator signed char() const { static_assert(sizeof(T) == 0, "a real is declared where the function takes a whole number"); return 0; }
    operator unsigned char() const { static_assert(sizeof(T) == 0, "a real is declared where the function takes a whole number"); return 0; }
    operator short() const { static_assert(sizeof(T) == 0, "a real is declared where the function takes a whole number"); return 0; }
    operator unsigned short() const { static_assert(sizeof(T) == 0, "a real is declared where the function takes a whole number"); return 0; }
    operator int() const { static_assert(sizeof(T) == 0, "a real is declared where the function takes a whole number"); return 0; }
    operator unsigned() const { static_assert(sizeof(T) == 0, "a real is declared where the function takes a whole number"); return 0; }
    operator long() const { static_assert(sizeof(T) == 0, "a real is declared where the function takes a whole number"); return 0; }
    operator unsigned long() const { static_assert(sizeof(T) == 0, "a real is declared where the function takes a whole number"); return 0; }
    operator long long() const { static_assert(sizeof(T) == 0, "a real is declared where the function takes a whole number"); return 0; }
    operator unsigned long long() const { static_assert(sizeof(T) == 0, "a real is declared where the function takes a whole number"); return 0; }
};
template <class T> struct Char {
    unsigned char value;
    char exact() const { static_assert(sizeof(T) == 0, "a char is declared, and the function's overloads leave a doubt"); return 0; }
    operator char() const { return static_cast<char>(value); }
    operator unsigned char() const { return value; }
    operator short() const { return value; }
    operator unsigned short() const { return value; }
    operator int() const { return value; }
    operator unsigned() const { return value; }
    operator long() const { return value; }
    operator unsigned long() const { return value; }
    operator long long() const { return value; }
    operator unsigned long long() const { return value; }
    operator bool() const { static_assert(sizeof(T) == 0, "a char is declared, and what the function takes cannot hold every char"); return 0; }
    operator signed char() const { static_assert(sizeof(T) == 0, "a char is declared, and what the function takes cannot hold every char"); return 0; }
    operator float() const { static_assert(sizeof(T) == 0, "a char is declared where the function takes a real"); return 0; }
    operator double() const { static_assert(sizeof(T) == 0, "a char is declared where the function takes a real"); return 0; }
    operator long double() const { static_assert(sizeof(T) == 0, "a char is declared where the function takes a real"); return 0; }
};

// A variable, reached by reference as far as here; C alone needs its address.
template <class T> struct Address {
    T &variable;
    operator T *() const { return &variable; }
    operator const T *() const { static_assert(sizeof(T) == 0, "the parameter is declared with &, and the function cannot change it"); return 0; }
    operator bool() const { static_assert(sizeof(T) == 0, "& is declared where the function takes something else"); return 0; }
    operator void *() const { static_assert(sizeof(T) == 0, "& is declared where the function takes something else"); return 0; }
    operator const void *() const { static_assert(sizeof(T) == 0, "& is declared where the function takes something else"); return 0; }
};
template <class T, bool Counted> struct List {
    T *at;
    const ShmArray *handle;
    operator T *() const { static_assert(Counted, "the function takes a pointer: say what counts it, as v[n]"); return at; }
    operator const T *() const { static_assert(Counted, "the function takes a pointer: say what counts it, as v[n]"); return at; }
    operator std::vector<T>() const { return std::vector<T>(at, at + shm_array_dim(handle, 0)); }
    operator bool() const { static_assert(sizeof(T) == 0, "an array is declared where the function takes something else"); return 0; }
    operator void *() const { static_assert(sizeof(T) == 0, "an array is declared where the function takes something else"); return 0; }
    operator const void *() const { static_assert(sizeof(T) == 0, "an array is declared where the function takes something else"); return 0; }
};
template <class T, bool Counted, bool Literal> struct Text {
    T *at;
    const ShmArray *handle;
    operator T *() const { static_assert(Counted, "the function may write the text: say what counts its room, as s[n]"); static_assert(!Literal, "the function may write the text, and a call gives one that no variable holds"); return at; }
    operator const T *() const { return at; }
    operator std::string() const { return std::string(at); }
    operator bool() const { static_assert(sizeof(T) == 0, "a text is declared where the function takes something else"); return 0; }
    operator void *() const { static_assert(sizeof(T) == 0, "a text is declared where the function takes something else"); return 0; }
    operator const void *() const { static_assert(sizeof(T) == 0, "a text is declared where the function takes something else"); return 0; }
};
template <class T, bool Counted> struct Table {
    T **rows;
    const ShmArray *handle;
    operator T **() const { static_assert(sizeof(T) == 0, "the function could exchange the rows: it must take T *const *"); return 0; }
    operator T *const *() const { static_assert(Counted, "the function takes a pointer: say what counts it, as v[n]"); return rows; }
    operator const T *const *() const { static_assert(Counted, "the function takes a pointer: say what counts it, as v[n]"); return rows; }
    operator std::vector<std::vector<T> >() const {
        std::vector<std::vector<T> > all;
        for (int i = 0; i < shm_array_dim(handle, 0); ++i) all.push_back(std::vector<T>(rows[i], rows[i] + shm_array_dim(shm_get_ref(handle, i), 0)));
        return all;
    }
    operator bool() const { static_assert(sizeof(T) == 0, "a table is declared where the function takes something else"); return 0; }
    operator void *() const { static_assert(sizeof(T) == 0, "a table is declared where the function takes something else"); return 0; }
    operator const void *() const { static_assert(sizeof(T) == 0, "a table is declared where the function takes something else"); return 0; }
};
template <class T, bool Counted, bool Roomed> struct Page {
    T **rows;
    const ShmArray *handle;
    operator T **() const { static_assert(sizeof(T) == 0, "the function could exchange the rows: it must take char *const *"); return 0; }
    operator T *const *() const { static_assert(Counted && Roomed, "the function may write the rows: say what counts them and their room, as t[n][m]"); return rows; }
    operator const T *const *() const { static_assert(Counted, "the function takes a pointer: say what counts it, as v[n]"); return rows; }
    operator std::vector<std::string>() const { return std::vector<std::string>(rows, rows + shm_array_dim(handle, 0)); }
    operator bool() const { static_assert(sizeof(T) == 0, "a table is declared where the function takes something else"); return 0; }
    operator void *() const { static_assert(sizeof(T) == 0, "a table is declared where the function takes something else"); return 0; }
    operator const void *() const { static_assert(sizeof(T) == 0, "a table is declared where the function takes something else"); return 0; }
};

// What no function expects: one that takes it takes anything at all.
template <class T> struct Stranger {};

// The order in which a function's ways of being called are tried.
struct Third {};
struct Second : Third {};
struct First : Second {};

// What a function may answer: a number or a char. A bool, an enum or a struct is none of Shalimar's types.
inline void answer_must_be_int_real_or_char(char *) {}
inline void answer_must_be_int_real_or_char(signed char *) {}
inline void answer_must_be_int_real_or_char(unsigned char *) {}
inline void answer_must_be_int_real_or_char(short *) {}
inline void answer_must_be_int_real_or_char(unsigned short *) {}
inline void answer_must_be_int_real_or_char(int *) {}
inline void answer_must_be_int_real_or_char(unsigned *) {}
inline void answer_must_be_int_real_or_char(long *) {}
inline void answer_must_be_int_real_or_char(unsigned long *) {}
inline void answer_must_be_int_real_or_char(long long *) {}
inline void answer_must_be_int_real_or_char(unsigned long long *) {}
inline void answer_must_be_int_real_or_char(float *) {}
inline void answer_must_be_int_real_or_char(double *) {}
inline void answer_must_be_int_real_or_char(long double *) {}

template <class R> int answerInt(R answer) {
    static_assert(std::is_integral<R>::value, "declared <int>, and the function answers no whole number");
    static_assert(std::numeric_limits<R>::digits <= std::numeric_limits<int>::digits, "declared <int>, and int cannot hold every answer");
    return static_cast<int>(answer);
}
template <class R> double answerReal(R answer) {
    static_assert(std::is_arithmetic<R>::value, "declared <real>, and the function answers no number");
    static_assert(std::numeric_limits<R>::digits <= std::numeric_limits<double>::digits, "declared <real>, and real cannot hold every answer");
    return static_cast<double>(answer);
}
template <class R> int answerChar(R answer) {
    static_assert(std::is_same<R, char>::value || std::is_same<R, unsigned char>::value, "declared <char>, and the function answers no char");
    return static_cast<unsigned char>(answer);
}

inline void uncaught() { shm_foreign_threw("a foreign function", "an exception that nothing could catch"); }
static const std::terminate_handler former = std::set_terminate(uncaught);
}
)cpp";

const char* const kWordsChanged =
    "defined(auto) || defined(catch) || defined(char) || defined(class) || defined(const) || defined(decltype) || "
    "defined(double) || defined(extern) || defined(int) || defined(nullptr) || defined(reinterpret_cast) || defined(return) || "
    "defined(static_assert) || defined(static_cast) || defined(template) || defined(try) || defined(typename) || "
    "defined(unsigned) || defined(void) || !(true) || (false)";

}
