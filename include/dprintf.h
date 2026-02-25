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

#endif



