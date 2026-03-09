/*
 * E89 Pedagogical & Technical Lab
 * project: dprint
 * created on:  2026-02-24 - 10:22 +0100
 * 1st author:  teddy.marielouise
 * description: main function
 */

#include <unistd.h>
#include "dprintf.h"

static int positive(va_list ap, int fd);

int stu_dprintf(int fd, const char *pattern, ...)
{
    va_list ap;
    int i;
    int total_len;

    i = 0;
    total_len = 0;
    va_start(ap, pattern);
    while (pattern[i] != '\0') {
        if (pattern[i] == '%' && pattern[i + 1] == '+'
            && pattern[i + 2] == 'd' ) {
            total_len += positive(ap, fd);
            i += 2;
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

static int positive(va_list ap, int fd)
{
    int nb;
    int n;
    unsigned long abs_nb;

    n = 0;
    nb = va_arg(ap, int);
    if (nb >= 0) {
        n += write(fd, "+", 1);
        abs_nb = (unsigned long) nb;
    } else {
        n += write(fd, "-", 1);
        abs_nb = (unsigned long) -((long) nb);
    }
    n += stu_put_nbr(abs_nb, "0123456789", 10, fd);
    return (n);
}
