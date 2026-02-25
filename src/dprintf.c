/*
 * E89 Pedagogical & Technical Lab
 * project: dprint
 * created on:  2026-02-24 - 10:22 +0100
 * 1st author:  teddy.marielouise
 * description: main function
 */
#include <unistd.h>
#include "dprintf.h"

static unsigned int stu_strlen(const char *str);
static int stu_put_nbr(long n, const char *base,
                       unsigned int base_len, int fd);
static int nb_len_str(long nb, unsigned int base_len);
static int c(va_list ap, int fd);
static int s(va_list ap, int fd);
static int d(va_list ap, int fd);
static int pc(va_list ap, int fd);
static int x(va_list ap, int fd);
static int p(va_list ap, int fd);
static int b(va_list ap, int fd);
static int o(va_list ap, int fd);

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
    int i = 0;
    unsigned int j;
    int total_len;

    total_len = 0;
    va_start(ap, pattern);
    while (pattern[i] != '\0') {
        if (pattern[i] == '%' && pattern[i + 1] != '\0') {
            i += 1;
            j = 0;
            while (j < PRINT_TABLE_LEN) {
                if (pattern[i] == PRINT_TABLE[j].name) {
                    total_len += PRINT_TABLE[j].fptr(ap, fd);
                    break;
                }
                j += 1;
            }
        } else {
            total_len += write(fd, &pattern[i], 1);
        }
        i += 1;
    }
    va_end(ap);
    return (total_len);
}

static int c(va_list ap, int fd)
{
    char character = (char) va_arg(ap, int);
    return (write(fd, &character, 1));
}

static int s(va_list ap, int fd)
{
    char *str = va_arg(ap, char *);

    if (str == NULL) {
        str = "(null)";
    }
    return (write(fd, str, stu_strlen(str)));
}

static int d(va_list ap, int fd)
{
    int nb = va_arg(ap, int);
    int count = 0;
    unsigned int n;

    if (nb < 0) {
        count += write(fd, "-", 1);
        n = (unsigned int)(-nb);
    } else {
        n = (unsigned int)nb;
    }
    return (count + stu_put_nbr(n, "0123456789", 10, fd));
}

static int pc(va_list ap, int fd)
{
    char p = '%';
    (void)ap;
    return (write(fd, &p, 1));
}

static int x(va_list ap, int fd)
{
    unsigned int nb = va_arg(ap, unsigned int);
    return (stu_put_nbr((unsigned long) nb, "0123456789abcdef", 16, fd));
}

static int p(va_list ap, int fd)
{
    long ptr;

    ptr = va_arg(ap, long);
    if (ptr == 0) {
        return (write(fd, "(null)", 6));
    }
    write(fd, "0x", 2);
    return (2 + stu_put_nbr(ptr, "0123456789abcdef", 16, fd));
}

static int b(va_list ap, int fd)
{
    unsigned int nb = va_arg(ap, unsigned int);
    return (stu_put_nbr((long) nb, "01", 2, fd));
}

static int o(va_list ap, int fd)
{
    unsigned int nb = va_arg(ap, unsigned int);
    return (stu_put_nbr((long) nb, "01234567", 8, fd));
}

static unsigned int stu_strlen(const char *str)
{
    unsigned int length = 0;
    while (str && str[length] != '\0') {
        length += 1;
    }
    return (length);
}

static int stu_put_nbr(long n, const char *base,
                       unsigned int base_len, int fd)
{
    int count = 0;

    if (n >= base_len) {
        count += stu_put_nbr(n / base_len, base, base_len, fd);
    }
    write(fd, &base[n % base_len], 1);
    return (nb_len_str(n, base_len));
}

static int nb_len_str(long nb, unsigned int base_len)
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

