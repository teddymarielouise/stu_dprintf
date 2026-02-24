/*
 * E89 Pedagogical & Technical Lab
 * project: dprint
 * created on:  2026-02-24 - 10:23 +0100
 * 1st author:  teddy.marielouise
 * description: test
 */

#include <criterion/criterion.h>
#include <criterion/redirect.h>
#include <stdio.h>

#include "dprintf.h"

void redirect_all_std(void)
{
    cr_redirect_stdout();
    cr_redirect_stderr();
}

// Test 1 : Affichage d'une chaîne simple et valeur de retour
Test(stu_dprintf, simple_string, .init = redirect_all_std) {
    int ret = stu_dprintf("Hello");

    cr_assert_stdout_eq_str("Hello");
    cr_assert_eq(ret, 5, "Attendu: 5, Reçu: %d", ret);
}

// Test 2 : Test du caractère (%c)
Test(stu_dprintf, test_char, .init = redirect_all_std) {
    int ret = stu_dprintf("Char: %c", 'A');

    cr_assert_stdout_eq_str("Char: A");
    cr_assert_eq(ret, 7);
}

// Test 3 : Test de la chaîne (%s)
Test(stu_dprintf, test_string, .init = redirect_all_std) {
    int ret = stu_dprintf("%s is cool", "C");

    cr_assert_stdout_eq_str("C is cool");
    cr_assert_eq(ret, 9);
}

// Test 4 : Test du nombre décimal (%d)
Test(stu_dprintf, test_decimal, .init = redirect_all_std) {
    int ret = stu_dprintf("Nb: %d", 123);

    cr_assert_stdout_eq_str("Nb: 123");
    cr_assert_eq(ret, 7);
}

// Test 5 : Test du flag de pourcentage (%%)
Test(stu_dprintf, test_percent, .init = redirect_all_std) {
    int ret = stu_dprintf("100%%");

    cr_assert_stdout_eq_str("100%");
    cr_assert_eq(ret, 4);
}

// Test 6 : Mixte de plusieurs arguments
Test(stu_dprintf, mixed_args, .init = redirect_all_std) {
    int ret = stu_dprintf("%d %s %c", 42, "units", '!');

    cr_assert_stdout_eq_str("42 units !");
    cr_assert_eq(ret, 10);
}

// Tests pour le spécificateur %x (Base 16)
Test(stu_dprintf, output_hex, .init = redirect_all_std) {
    int ret = stu_dprintf("%x", 255);
    cr_assert_stdout_eq_str("ff");
    cr_assert_eq(ret, 2);
}

Test(stu_dprintf, output_hex_zero, .init = redirect_all_std) {
    int ret = stu_dprintf("%x", 0);
    cr_assert_stdout_eq_str("0");
    cr_assert_eq(ret, 1);
}

// Tests pour le spécificateur %o (Base 8)
Test(stu_dprintf, output_octal, .init = redirect_all_std) {
    int ret = stu_dprintf("%o", 64);
    cr_assert_stdout_eq_str("100");
    cr_assert_eq(ret, 3);
}

Test(stu_dprintf, output_octal_large, .init = redirect_all_std) {
    int ret = stu_dprintf("%o", 255);
    cr_assert_stdout_eq_str("377");
    cr_assert_eq(ret, 3);
}

// Tests pour le spécificateur %b (Base 2)
Test(stu_dprintf, output_binary, .init = redirect_all_std) {
    int ret = stu_dprintf("%b", 5);
    cr_assert_stdout_eq_str("101");
    cr_assert_eq(ret, 3);
}

Test(stu_dprintf, output_binary_large, .init = redirect_all_std) {
    int ret = stu_dprintf("%b", 10);
    cr_assert_stdout_eq_str("1010");
    cr_assert_eq(ret, 4);
}

// Test de mélange des bases
Test(stu_dprintf, output_mixed_bases, .init = redirect_all_std) {
    int ret = stu_dprintf("x:%x o:%o b:%b", 16, 16, 16);
    cr_assert_stdout_eq_str("x:10 o:20 b:10000");
    cr_assert_eq(ret, 17);
}
