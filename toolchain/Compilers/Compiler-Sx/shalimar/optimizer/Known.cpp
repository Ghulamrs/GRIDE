// Known.cpp - 2026-12-27 - G. R. Akhtar
// What the optimizer knows of the functions a program calls: the runtime's, by name.
// ISO C++14.
#include "Known.h"

namespace shalimar {

namespace {

const char* const kAnswers[] = {
    "shm_array_dim", "shm_text_compare", "shm_loop_int_run", "shm_loop_int_advance", "shm_loop_real_value",
    "shm_loop_real_run", "shm_real_add", "shm_real_sub", "shm_real_mul", "shm_real_div", "shm_real_mod",
    "shm_real_pow", "shm_real_eq", "shm_real_ne", "shm_real_lt", "shm_real_gt", "shm_real_le", "shm_real_ge",
    "shm_real_and", "shm_real_or", "shm_real_truth", "shm_int_eq", "shm_int_ne", "shm_int_lt", "shm_int_gt",
    "shm_int_le", "shm_int_ge", "shm_int_and", "shm_int_or", "shm_int_to_real", "shm_fn_max_real",
    "shm_fn_min_real", "shm_fn_max_int", "shm_fn_min_int"};

const char* const kQuiet[] = {
    "shm_print_int", "shm_print_real", "shm_print_char", "shm_print_array", "shm_print_places", "shm_line_end",
    "shm_text_release", "shm_array_release", "shm_leave", "shm_globals_made"};

const Maker kMakers[] = {
    {"shm_quat_of_vector", 4, {3, 0}},     {"shm_quat_of_matrix", 4, {9, 0}},     {"shm_quat_matrix", 9, {4, 0}},
    {"shm_quat_axis", 3, {4, 0}},          {"shm_qrotrix_about_x", 4, {0, 0}},    {"shm_qrotrix_about_y", 4, {0, 0}},
    {"shm_qrotrix_about_z", 4, {0, 0}},    {"shm_qrotrix_about_zyx", 4, {3, 0}},  {"shm_qrotrix_about_zxy", 4, {3, 0}},
    {"shm_rotrix_about_x", 9, {0, 0}},     {"shm_rotrix_about_y", 9, {0, 0}},     {"shm_rotrix_about_z", 9, {0, 0}},
    {"shm_rotrix_of_vector", 9, {3, 0}},   {"shm_rotrix_axis", 3, {9, 0}}};

}

bool isOwn(const std::string& name) {
    return name.compare(0, 5, "shmf_") == 0 || name == "shm_user_main";
}

bool onlyAnswers(const std::string& name) {
    for (const char* known : kAnswers)
        if (name == known) return true;
    return false;
}

const Maker* makerOf(const std::string& name) {
    for (const Maker& known : kMakers)
        if (name == known.name) return &known;
    return nullptr;
}

bool isQuiet(const std::string& name) {
    for (const char* known : kQuiet)
        if (name == known) return true;
    return onlyAnswers(name);
}

}
