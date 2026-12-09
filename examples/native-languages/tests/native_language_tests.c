#include "ivhs_native.h"

#include <limits.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>

#define CHECK(condition)                                                        \
    do {                                                                        \
        if (!(condition)) {                                                     \
            fprintf(stderr, "FAIL: %s:%d: %s\\n", __FILE__, __LINE__, #condition); \
            return EXIT_FAILURE;                                                \
        }                                                                       \
    } while (0)

int main(void)
{
    int32_t sum = 0;

    CHECK(ivhs_checked_add_i32(19, 23, &sum));
    CHECK(sum == 42);
    sum = 7;
    CHECK(!ivhs_checked_add_i32(INT32_MAX, 1, &sum));
    CHECK(sum == 7);
    CHECK(!ivhs_checked_add_i32(INT32_MIN, -1, &sum));
    CHECK(sum == 7);
    CHECK(!ivhs_checked_add_i32(1, 2, NULL));

    CHECK(ivhs_checked_sub_i32(19, 23, &sum));
    CHECK(sum == -4);
    CHECK(ivhs_checked_sub_i32(INT32_MIN, INT32_MIN, &sum));
    CHECK(sum == 0);
    sum = 9;
    CHECK(!ivhs_checked_sub_i32(INT32_MIN, 1, &sum));
    CHECK(sum == 9);
    CHECK(!ivhs_checked_sub_i32(INT32_MAX, -1, &sum));
    CHECK(sum == 9);
    CHECK(!ivhs_checked_sub_i32(1, 2, NULL));

    CHECK(ivhs_checked_mul_i32(-7, 6, &sum));
    CHECK(sum == -42);
    CHECK(ivhs_checked_mul_i32(-7, -6, &sum));
    CHECK(sum == 42);
    CHECK(ivhs_checked_mul_i32(INT32_MIN, 1, &sum));
    CHECK(sum == INT32_MIN);
    sum = 11;
    CHECK(!ivhs_checked_mul_i32(INT32_MAX, 2, &sum));
    CHECK(sum == 11);
    CHECK(!ivhs_checked_mul_i32(INT32_MIN, -1, &sum));
    CHECK(sum == 11);
    CHECK(!ivhs_checked_mul_i32(1, 2, NULL));

#if defined(IVHS_HAVE_X86_64_GAS)
    CHECK(ivhs_asm_add_gas(19, 23) == 42);
    CHECK(ivhs_asm_sub_gas(-19, 23) == -42);
    CHECK(ivhs_asm_mul_gas(-7, 6) == -42);
#endif

#if defined(IVHS_HAVE_NASM)
    CHECK(ivhs_asm_add_nasm(19, 23) == 42);
    CHECK(ivhs_asm_sub_nasm(-19, 23) == -42);
    CHECK(ivhs_asm_mul_nasm(-7, 6) == -42);
#endif

    puts("native C, Swift-callable and assembly ABI tests passed");
    return EXIT_SUCCESS;
}
