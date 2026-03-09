/* -
*  E89 Pedagogical & Technical Lab
*  project: dprint
*  created on:  2026-02-10 - 10:23 +0100
*  1st author:  teddy.marielouise
*  description: header
*/

#ifndef DPRINTF
#define DPRINTF

#include <stdarg.h>

struct print_table  {
    char name;
    int (*fptr)(va_list ap, int fd);
};

int stu_dprintf(int fd, const char *pattern, ...);

int stu_put_nbr(unsigned long n, const char *base, unsigned int base_len, int fd);
int nb_len_str(long nb, unsigned int base_len);
int find_format_and_print(int fd, char specifier, va_list ap);
unsigned int stu_strlen(const char *str);

int c(va_list ap, int fd);
int s(va_list ap, int fd);
int d(va_list ap, int fd);
int pc(va_list ap, int fd);
int x(va_list ap, int fd);
int p(va_list ap, int fd);
int b(va_list ap, int fd);
int o(va_list ap, int fd);

#endif



