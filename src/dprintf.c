/*
 * E89 Pedagogical & Technical Lab
 * project: dprint
 * created on:  2026-02-24 - 10:22 +0100
 * 1st author:  teddy.marielouise
 * description: main function
 */
#include <unistd.h>
#include "dprintf.h"

unsigned int stu_strlen(const char *str);
int stu_put_nbr(long n, const char *base, unsigned int base_len, int fd);
int nb_len_str(long nb, unsigned int base_len);
int find_format_and_print(int fd, char specifier, va_list ap);

const struct print_table PRINT_TABLE[] = {
    {'c', c},
    {'s', s},
    {'d', d},
    {'x', x},
    {'p', p},
    {'b', b},
    {'o', o},
    {'%', pc}
};

const unsigned int PRINT_TABLE_LEN = sizeof(PRINT_TABLE) /
    sizeof(struct print_table);

int stu_dprintf(int fd, const char *pattern, ...)
{
    va_list ap;
    int i;
    int total_len;
    char plus;

    i = 0;
    total_len = 0;
    plus = '+';
    va_start(ap, pattern);
    while (pattern[i] != '\0') {
        if (pattern[i] == '%' && pattern[i + 1] == '+') {
            total_len += write(fd, &plus, 1);
            i += 2;
            total_len += find_format_and_print(fd, pattern[i], ap);
        } else if (pattern[i] == '%' && pattern[i + 1] != '\0') {
            i += 1;
            total_len += find_format_and_print(fd, pattern[i], ap);
        } else {
            total_len += write(fd, &pattern[i], 1);
        }
        i += 1;
    }
    va_end(ap);
    return (total_len);
}

unsigned int stu_strlen(const char *str)
{
    unsigned int length = 0;
    while (str && str[length] != '\0') {
        length += 1;
    }
    return (length);
}

int stu_put_nbr(long n, const char *base,
                       unsigned int base_len, int fd)
{
    int count = 0;

    if (n >= base_len) {
        count += stu_put_nbr(n / base_len, base, base_len, fd);
    }
    write(fd, &base[n % base_len], 1);
    return (nb_len_str(n, base_len));
}

int nb_len_str(long nb, unsigned int base_len)
{
    int i;

    i = 0;
    if (nb < 0) {
        nb =- nb;
    }
    while (nb >= base_len) {
        nb /= base_len;
        i += 1;
    }
    return (i + 1);
}

int find_format_and_print(int fd, char specifier, va_list ap)
{
    unsigned int j;
    int len;

    j = 0;
    len = 0;
    while (j < PRINT_TABLE_LEN) {
        if (specifier == PRINT_TABLE[j].name) {
            len = PRINT_TABLE[j].fptr(ap, fd);
            return (len);
        }
        j += 1;
    }
    return (0);
}
