/*
 * E89 Pedagogical & Technical Lab
 * project: dprintf
 * created on:  2026-03-04 - 11:38 +0100
 * 1st author:  teddy.marielouise
 * description: functions that manage %*
 */

#include <unistd.h>
#include "dprintf.h"

int c(va_list ap, int fd)
{
    char character;

    character = (char) va_arg(ap, int);
    return (write(fd, &character, 1));
}

int s(va_list ap, int fd)
{
    char *str;

    str = va_arg(ap, char *);
    if (str == NULL) {
        str = "(null)";
    }
    return (write(fd, str, stu_strlen(str)));
}

int d(va_list ap, int fd)
{
    int nb;
    int n;
    unsigned long abs_nb;

    n = 0;
    nb = va_arg(ap, int);
    if (nb < 0) {
        n += write(fd, "-", 1);
        abs_nb = (unsigned long) -((long) nb);
    } else {
        abs_nb = (unsigned long) nb;
    }
    n += stu_put_nbr(abs_nb, "0123456789", 10, fd);
    return (n);
}

int pc(va_list ap, int fd)
{
    char p;

    p = '%';
    (void)ap;
    return (write(fd, &p, 1));
}

int x(va_list ap, int fd)
{
    unsigned int nb;

    nb = va_arg(ap, unsigned int);
    return (stu_put_nbr((unsigned long) nb, "0123456789abcdef", 16, fd));
}

int p(va_list ap, int fd)
{
    long ptr;

    ptr = va_arg(ap, long);
    if (ptr == 0) {
        return (write(fd, "(null)", 6));
    }
    write(fd, "0x", 2);
    return (2 + stu_put_nbr(ptr, "0123456789abcdef", 16, fd));
}

int b(va_list ap, int fd)
{
    unsigned int nb;

    nb = va_arg(ap, unsigned int);
    return (stu_put_nbr((unsigned long) nb, "01", 2, fd));
}

int o(va_list ap, int fd)
{
    unsigned int nb;

    nb = va_arg(ap, unsigned int);
    return (stu_put_nbr((unsigned long) nb, "01234567", 8, fd));
}
