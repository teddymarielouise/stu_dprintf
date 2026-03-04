/*
 * E89 Pedagogical & Technical Lab
 * project: dprint
 * created on:  2026-02-24 - 10:23 +0100
 * 1st author:  teddy.marielouise
 * description: test criterion
 */

#include "dprintf.h"
#include <criterion/criterion.h>
#include <criterion/new/assert.h>
#include <criterion/redirect.h>
#include <stdio.h>
#include <limits.h>

void redirect_all_std(void)
{
    cr_redirect_stdout();
    cr_redirect_stderr();
}

Test(stu_dprintf, char_basic, .init = redirect_all_std) {
    int ret = stu_dprintf(1, "Char: [%c]", 'A');
    cr_assert(eq(i32, ret, 9));
    cr_assert_stdout_eq_str("Char: [A]");
}

Test(stu_dprintf, string_null, .init = redirect_all_std) {
    int ret = stu_dprintf(1, "%s", (char *)NULL);
    cr_assert(eq(i32, ret, 6));
    cr_assert_stdout_eq_str("(null)");
}

Test(stu_dprintf, int_zero, .init = redirect_all_std) {
    int ret = stu_dprintf(1, "%d", 0);
    cr_assert(eq(i32, ret, 1));
    cr_assert_stdout_eq_str("0");
}

Test(stu_dprintf, int_negative, .init = redirect_all_std) {
    int ret = stu_dprintf(1, "%d", -123);
    cr_assert(eq(i32, ret, 4));
    cr_assert_stdout_eq_str("-123");
}

Test(stu_dprintf, int_min, .init = redirect_all_std) {
    int ret = stu_dprintf(1, "%d", INT_MIN);
    cr_assert(eq(i32, ret, 11));
    cr_assert_stdout_eq_str("-2147483648");
}

Test(stu_dprintf, percent_only, .init = redirect_all_std) {
    int ret = stu_dprintf(1, "%%");
    cr_assert(eq(i32, ret, 1));
    cr_assert_stdout_eq_str("%");
}

Test(stu_dprintf, mixed_args, .init = redirect_all_std) {
    int ret = stu_dprintf(1, "%d %s %c %%", 42, "test", 'Z');
    cr_assert(eq(i32, ret, 11));
    cr_assert_stdout_eq_str("42 test Z %");
}

Test(stu_dprintf, fd_stderr, .init = redirect_all_std) {
    int ret = stu_dprintf(2, "Critical Error");
    cr_assert(eq(i32, ret, 14));
    cr_assert_stderr_eq_str("Critical Error");
}

Test(stu_dprintf, positive_negative, .init = redirect_all_std)
{
    int n = stu_dprintf(1, "%+d", -2);
    cr_assert(eq(i32, n, 2));
    cr_assert_stdout_eq_str("-2");
}

Test(stu_dprintf, ptr, .init = redirect_all_std)
{
    char *ptr;
    int n;

    ptr = (void *) 0;
    n = stu_dprintf(1, "%p", ptr);
    cr_assert_eq(n, 6);
    cr_assert_stdout_eq_str("(null)");
}
