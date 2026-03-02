/*
 * E89 Pedagogical & Technical Lab
 * project: dprint
 * created on:  2026-02-24 - 10:23 +0100
 * 1st author:  teddy.marielouise
 * description: test
 */

#include <criterion/criterion.h>
#include <criterion/new/assert.h>
#include <criterion/redirect.h>
#include <stdio.h>
#include "dprintf.h"

void redirect_all_std(void)
{
    cr_redirect_stdout();
    cr_redirect_stderr();
}

Test(stu_dprintf, simple_string, .init = redirect_all_std) {
    int ret = stu_dprintf(1, "Hello%d", 42);

    cr_assert(eq(i32, ret, 7));
    cr_assert_stdout_eq_str("Hello42");
}

Test(stu_dprintf, empty_string, .init = redirect_all_std) {
    cr_assert(eq(i32, stu_dprintf(1, ""), 0));
    cr_assert_stdout_eq_str("");
}

Test(stu_dprintf, complex_format, .init = redirect_all_std) {
    int ret = stu_dprintf(1, "%s: %d", "Score", 100);

    cr_assert(eq(i32, ret, 10));
    cr_assert_stdout_eq_str("Score: 100");
}
