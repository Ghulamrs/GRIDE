
#ifndef SHALIMAR_RUNTIME_H
#define SHALIMAR_RUNTIME_H

/* **Readable from C89, because cc1 is a C89 compiler and this is cc1's own
   project.** <stdint.h> is C99; asking for it unconditionally meant the one C
   compiler written alongside this runtime could not compile a single line
   against it - which was true until 2026-08-26 and nobody had tried.

   The two widths are all this header uses. Where <stdint.h> exists it is the
   authority; where it does not, C89's own types cover both models: int is 32
   bits on every target here, and the 64-bit type follows the data model. */
#if defined(__cplusplus) || (defined(__STDC_VERSION__) && __STDC_VERSION__ >= 199901L)
#include <stdint.h>
#else
typedef int int32_t;
#if defined(_WIN64) || defined(__llp64__)
typedef long long int64_t;      /* LLP64: long is 32 bits */
#else
typedef long int64_t;           /* LP64 */
#endif
#endif

#ifdef __cplusplus
extern "C" {
#endif

#define SHM_INT   0
#define SHM_REAL  1
#define SHM_CHAR  2
#define SHM_REF   3

typedef struct ShmArray ShmArray;

void shm_begin(void);
int  shm_end(void);

void shm_user_main(void);

void shm_init_globals(void);

void shm_name_files(void);

void shm_line(int32_t unit, int32_t line);
void shm_line_back(int32_t unit, int32_t line);

void shm_name_file(int32_t unit, const char *name);

/* The program stops with "Error: <file> line <n>: <message>", the way the runtime's own failures end it: what a
   library built-in calls when the C function it wraps reports failure (docs\Runtime_Design.md 14.3). */
void shm_fail(const char *message);

int32_t shm_int_add(int32_t a, int32_t b);
int32_t shm_int_sub(int32_t a, int32_t b);
int32_t shm_int_mul(int32_t a, int32_t b);
int32_t shm_int_div(int32_t a, int32_t b);
int32_t shm_int_mod(int32_t a, int32_t b);
int32_t shm_int_pow(int32_t a, int32_t b);
int32_t shm_int_neg(int32_t a);

int32_t shm_int_eq(int32_t a, int32_t b);
int32_t shm_int_ne(int32_t a, int32_t b);
int32_t shm_int_lt(int32_t a, int32_t b);
int32_t shm_int_gt(int32_t a, int32_t b);
int32_t shm_int_le(int32_t a, int32_t b);
int32_t shm_int_ge(int32_t a, int32_t b);
int32_t shm_int_and(int32_t a, int32_t b);
int32_t shm_int_or(int32_t a, int32_t b);

double shm_real_add(double a, double b);
double shm_real_sub(double a, double b);
double shm_real_mul(double a, double b);
double shm_real_div(double a, double b);
double shm_real_mod(double a, double b);
double shm_real_pow(double a, double b);

int32_t shm_real_eq(double a, double b);
int32_t shm_real_ne(double a, double b);
int32_t shm_real_lt(double a, double b);
int32_t shm_real_gt(double a, double b);
int32_t shm_real_le(double a, double b);
int32_t shm_real_ge(double a, double b);
int32_t shm_real_and(double a, double b);
int32_t shm_real_or(double a, double b);

double  shm_int_to_real(int32_t value);
int32_t shm_real_to_int(double value);
int32_t shm_int_to_char(int32_t value);
int32_t shm_real_to_char(double value);

int32_t shm_real_truth(double value);

void    shm_loop_int_check(int32_t step);
int32_t shm_loop_int_run(int64_t value, int32_t end, int32_t step);
int64_t shm_loop_int_advance(int64_t value, int32_t step);

void    shm_loop_real_check(double start, double end, double step);
double  shm_loop_real_value(double start, double step, double pass);
int32_t shm_loop_real_run(double value, double end, double step);

void shm_enter(int32_t id, int32_t limit, const char *name);
void shm_enter_frame(int32_t id, int32_t limit, const char *name, int32_t need);
void shm_stack_room(int32_t start, int32_t room);
void shm_leave(int32_t id);

ShmArray *shm_array_make(int32_t element, int32_t rank, const int64_t *dims);
int32_t *shm_ref_int(ShmArray *array, int32_t index);
double *shm_ref_real(ShmArray *array, int32_t index);
char *shm_ref_char(ShmArray *array, int32_t index);
ShmArray *shm_array_from_text(const char *bytes, int32_t length);
ShmArray *shm_text_kept(int32_t which, const char *bytes, int32_t length);
void shm_text_release(ShmArray *text);
void shm_array_release(ShmArray *array);

int32_t shm_array_dim(const ShmArray *array, int32_t axis);
void shm_array_match(const ShmArray *array, const ShmArray *given);
ShmArray *shm_array_like(const ShmArray *array, const ShmArray *given);
void shm_array_expect(const ShmArray *array, int32_t axis, int32_t length);

int32_t shm_get_int(const ShmArray *array, int32_t index);
double  shm_get_real(const ShmArray *array, int32_t index);
int32_t shm_get_char(const ShmArray *array, int32_t index);
ShmArray *shm_get_ref(const ShmArray *array, int32_t index);

void shm_set_int(ShmArray *array, int32_t index, int32_t value);
void shm_set_real(ShmArray *array, int32_t index, double value);
void shm_set_char(ShmArray *array, int32_t index, int32_t value);
void shm_set_ref(ShmArray *array, int32_t index, ShmArray *value);

void shm_array_fill(ShmArray *destination, const ShmArray *source);

void      shm_text_join(ShmArray *into, int32_t count, int32_t characters, const int64_t *parts);
ShmArray *shm_text_concat(const ShmArray *a, const ShmArray *b);
int32_t   shm_text_compare(const ShmArray *a, const ShmArray *b);
ShmArray *shm_text_from_char(int32_t c);

double  shm_fn_sqrt(double x);
double  shm_fn_log(double x);
double  shm_fn_exp(double x);
double  shm_fn_hypot(double x, double y);
double  shm_fn_sin(double x);
double  shm_fn_cos(double x);
double  shm_fn_tan(double x);
double  shm_fn_asin(double x);
double  shm_fn_acos(double x);
double  shm_fn_atan(double x);
double  shm_fn_atan2(double y, double x);
double  shm_fn_pow(double x, double y);
double  shm_fn_round(double x);
double  shm_fn_ceil(double x);
double  shm_fn_floor(double x);
double  shm_fn_trunc(double x);
double  shm_fn_abs_real(double x);
int32_t shm_fn_abs_int(int32_t x);
double  shm_fn_max_real(double a, double b);
double  shm_fn_min_real(double a, double b);
int32_t shm_fn_max_int(int32_t a, int32_t b);
int32_t shm_fn_min_int(int32_t a, int32_t b);

void shm_print_int(int32_t value);
void shm_print_real(double value);
void shm_print_char(int32_t value);
void shm_print_array(const ShmArray *array);
void shm_print_places(int32_t places);
void shm_line_end(void);

int32_t shm_file_open(const ShmArray *name);
int32_t shm_file_create(const ShmArray *name);
int32_t shm_file_getch(int32_t handle);
int32_t shm_file_putch(int32_t handle, int32_t c);
int32_t shm_file_close(int32_t handle);

/* The matrix, rotrix and quat types: a matrix is its rows one after another, a quaternion its scalar and then
   its vector. Each function is given where its operands and its result are, and their sizes. */
void shm_matrix_add(double *result, const double *left, const double *right, int32_t count);
void shm_matrix_sub(double *result, const double *left, const double *right, int32_t count);
void shm_matrix_neg(double *result, const double *of, int32_t count);
void shm_matrix_scale(double *result, const double *of, double by, int32_t count);
void shm_matrix_divide(double *result, const double *of, double by, int32_t count);
int32_t shm_matrix_equal(const double *left, const double *right, int32_t count);
void shm_matrix_apply(double *result, const double *matrix, const double *vector, int32_t rows, int32_t columns);
void shm_matrix_apply_left(double *result, const double *vector, const double *matrix, int32_t rows, int32_t columns);
void shm_matrix_multiply(double *result, const double *left, const double *right,
                         int32_t rows, int32_t inner, int32_t columns);
void shm_matrix_transpose(double *result, const double *of, int32_t rows, int32_t columns);
void shm_matrix_identity(double *result, int32_t order);
void shm_matrix_diagonal(double *result, const double *entries, int32_t order);
double shm_matrix_trace(const double *of, int32_t order);
void shm_matrix_column(double *result, const double *of, int32_t column, int32_t rows, int32_t columns);
void shm_matrix_join(double *result, const double *left, const double *right,
                     int32_t rows, int32_t leftColumns, int32_t rightColumns);
int32_t shm_matrix_is_symmetric(const double *of, int32_t order, double tolerance);
void shm_matrix_turn(double *result, double radians);
void shm_matrix_stack(double *result, const double *upper, const double *lower,
                      int32_t upperRows, int32_t lowerRows, int32_t columns);
void shm_matrix_set_column(double *matrix, const double *entries, int32_t column, int32_t rows, int32_t columns);

double shm_matrix_det(const double *of, int32_t order);
int32_t shm_matrix_try_invert(double *result, const double *of, int32_t order);
void shm_matrix_inverse(double *result, const double *of, int32_t order);
int32_t shm_matrix_is_invertible(const double *of, int32_t order);
int32_t shm_matrix_try_solve(double *result, const double *of, const double *right, int32_t order);
void shm_matrix_solve(double *result, const double *of, const double *right, int32_t order);
int32_t shm_matrix_is_rotation(const double *of, int32_t order, double tolerance);

void shm_vector_skew(double *result, const double *of);
double shm_vector_dot(const double *left, const double *right, int32_t count);
void shm_vector_cross(double *result, const double *left, const double *right);
double shm_vector_cross2(const double *left, const double *right);
double shm_vector_length(const double *of, int32_t count);
void shm_vector_normalize(double *result, const double *of, int32_t count);
double shm_vector_distance(const double *left, const double *right, int32_t count);
double shm_vector_length_squared(const double *of, int32_t count);
double shm_vector_distance_squared(const double *left, const double *right, int32_t count);
double shm_vector_angle(const double *left, const double *right, int32_t count);
void shm_vector_lerp(double *result, const double *from, const double *to, double part, int32_t count);
void shm_vector_project(double *result, const double *of, const double *onto, int32_t count);
void shm_vector_reject(double *result, const double *of, const double *from, int32_t count);
void shm_vector_reflect(double *result, const double *of, const double *normal, int32_t count);

void shm_rotrix_about_x(double *result, double radians);
void shm_rotrix_about_y(double *result, double radians);
void shm_rotrix_about_z(double *result, double radians);
void shm_rotrix_about(double *result, const double *axis, double radians);
void shm_rotrix_between(double *result, const double *from, const double *to);
void shm_rotrix_of_quat(double *result, const double *quat);
void shm_rotrix_inverse(double *result, const double *of);
double shm_rotrix_angle(const double *of);
void shm_rotrix_axis(double *result, const double *of);
void shm_rotrix_orthonormal(double *result, const double *of);
void shm_rotrix_slerp(double *result, const double *from, const double *to, double part);

void shm_quat_multiply(double *result, const double *left, const double *right);
void shm_quat_conjugate(double *result, const double *of);
double shm_quat_dot(const double *left, const double *right);
double shm_quat_norm(const double *of);
void shm_quat_normalize(double *result, const double *of);
void shm_quat_inverse(double *result, const double *of);
void shm_quat_rotate(double *result, const double *quat, const double *vector);
double shm_quat_angle(const double *of);
void shm_quat_axis(double *result, const double *of);
void shm_quat_about(double *result, const double *axis, double radians);
void shm_quat_of_vector(double *result, const double *vector);
void shm_quat_between(double *result, const double *from, const double *to);
void shm_quat_slerp(double *result, const double *from, const double *to, double part);
void shm_quat_matrix(double *result, const double *of);
void shm_quat_of_matrix(double *result, const double *matrix);

void shm_qrotrix_about_x(double *result, double radians);
void shm_qrotrix_about_y(double *result, double radians);
void shm_qrotrix_about_z(double *result, double radians);
void shm_qrotrix_about_zyx(double *result, const double *angles);
void shm_qrotrix_about_zxy(double *result, const double *angles);

/* What a compiled program asks besides: an entry's and a row's place, checked; a whole matrix copied,
   cleared and printed; the rotation vectors. */
int32_t shm_matrix_index(int32_t index, int32_t count);
double *shm_matrix_entry_at(double *matrix, int32_t count, int32_t index);
double *shm_matrix_row_at(double *matrix, int32_t rows, int32_t columns, int32_t row);
void shm_matrix_copy(double *result, const double *of, int32_t count);
void shm_matrix_clear(double *result, int32_t count);
int32_t shm_matrix_dim(int32_t rows, int32_t columns, int32_t axis);
void shm_array_to_matrix(double *result, const ShmArray *of, int32_t rows, int32_t columns);
void shm_array_to_vector(double *result, const ShmArray *of, int32_t rows, int32_t columns);
void shm_array_to_quat(double *result, const ShmArray *of);
void shm_vector_resize(double *result, const double *of, int32_t from, int32_t to);
void shm_quat_identity(double *result);
void shm_quat_vector(double *result, const double *of);
void shm_rotrix_of_vector(double *result, const double *vector);
void shm_rotrix_vector(double *result, const double *of);
void shm_print_matrix(const double *matrix, int32_t rows, int32_t columns);

#ifdef __cplusplus
}
#endif

#endif
