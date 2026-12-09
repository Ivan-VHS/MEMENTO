#include "ivhs_native.h"

#include <limits.h>
#include <stddef.h>

bool ivhs_checked_add_i32(int32_t lhs, int32_t rhs, int32_t *out_value)
{
    if (out_value == NULL) {
        return false;
    }

    if ((rhs > 0 && lhs > INT32_MAX - rhs) ||
        (rhs < 0 && lhs < INT32_MIN - rhs)) {
        return false;
    }

    *out_value = lhs + rhs;
    return true;
}

bool ivhs_checked_sub_i32(int32_t lhs, int32_t rhs, int32_t *out_value)
{
    if (out_value == NULL) {
        return false;
    }

    if ((rhs < 0 && lhs > INT32_MAX + rhs) ||
        (rhs > 0 && lhs < INT32_MIN + rhs)) {
        return false;
    }

    *out_value = lhs - rhs;
    return true;
}

bool ivhs_checked_mul_i32(int32_t lhs, int32_t rhs, int32_t *out_value)
{
    const int64_t product = (int64_t)lhs * (int64_t)rhs;

    if (out_value == NULL || product < INT32_MIN || product > INT32_MAX) {
        return false;
    }

    *out_value = (int32_t)product;
    return true;
}
