/*
 * E89 Pedagogical & Technical Lab
 * project: dprintf
 * created on:  2026-03-04 - 09:10 +0100
 * 1st author:  teddy.marielouise
 * description: tools function for dprintf
 */

#include <unistd.h>
#include "dprintf.h"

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

unsigned int stu_strlen(const char *str)
{
    unsigned int length;

    length = 0;
    while (str && str[length] != '\0') {
        length += 1;
    }
    return (length);
}

int stu_put_nbr(long nb, const char *base, unsigned int base_len, int fd)
{
    int count;

    count = 0;
    if (nb < 0) {
        count += write(fd, "-", 1);
        nb = -nb;
    }
    if (nb >= (long) base_len) {
        count += stu_put_nbr(nb / base_len, base, base_len, fd);
    }
    return (count += write(fd, &base[nb % base_len], 1));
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
