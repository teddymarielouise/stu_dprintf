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
static int stu_put_nbr(unsigned int n, char *base, int fd);
static int c(va_list ap, int fd);
static int s(va_list ap, int fd);
static int d(va_list ap, int fd);
static int pc(va_list ap, int fd);
static int x(va_list ap, int fd);
static int b(va_list ap, int fd);
static int o(va_list ap, int fd);

const struct print_table PRINT_TABLE[] = {
    {'c', c},
    {'s', s},
    {'d', d},
    {'x', x},
    {'b', b},
    {'o', o},
    {'%', pc}
};

const unsigned int PRINT_TABLE_LEN = sizeof(PRINT_TABLE) /
    sizeof(struct print_table);

int stu_dprintf(const char *pattern, ...)
{
    va_list ap;
    int i = 0;
    unsigned int j;
    int total_len = 0;

    va_start(ap, pattern);
    while (pattern[i] != '\0') {
        if (pattern[i] == '%' && pattern[i + 1] != '\0') {
            i += 1;
            j = 0;
            while (j < PRINT_TABLE_LEN) {
                if (pattern[i] == PRINT_TABLE[j].name) {
                    total_len += PRINT_TABLE[j].fptr(ap, 1);
                }
                j += 1;
            }
        } else {
            total_len += write(1, &pattern[i], 1);
        }
        i += 1;
    }
    va_end(ap);
    return (total_len);
}

static int c(va_list ap, int fd)
{
    char c;

    c = (char) va_arg(ap, int);
    return (write(fd, &c, 1));
}

static int s(va_list ap, int fd)
{
    char *s;
    (void) ap;

    s = "s";
    return (write(fd, s, stu_strlen(s)));
}

static int d(va_list ap, int fd)
{
    int nb;

    nb = va_arg(ap, int);
    return (stu_put_nbr(nb, fd));
}

static int pc(va_list ap, int fd)
{
    char s;

    s = '%';
    return (write(fd, s, 1));
}

static int x(va_list ap, int fd)
{
    unsigned int nb = va_arg(ap, unsigned int);
    return (stu_put_nbr(nb, "0123456789abcdef", fd));
}

static int b(va_list ap, int fd)
{
    unsigned int nb = va_arg(ap, unsigned int);
    return (stu_put_nbr(nb, "01", fd));
}

static int o(va_list ap, int fd)
{
    unsigned int nb = va_arg(ap, unsigned int);
    return (stu_put_nbr(nb, "012345678", fd));
}

static unsigned int stu_strlen(const char *str)
{
    unsigned int lenght;
    const char *p;

    lenght = 0;
    p = str;
    while (*p != '\0') {
        lenght += 1;
        p += 1;
    }
    return (lenght);
}

static int stu_put_nbr(unsigned int n, const char *base,
                            unsigned int base_len, int fd)
{
    int count = 0;

    if (n >= base_len) {
        count += stu_put_nbr_base(n / base_len, base, base_len, fd);
    }
    write(fd, &base[n % base_len], 1);
    return (count + 1);
}
