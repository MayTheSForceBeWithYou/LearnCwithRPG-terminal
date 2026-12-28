#include <stdio.h>
#include <string.h>
#include <ctype.h>
static int fails;
static void check(int c, const char *m){ if(!c){ fprintf(stderr,"FAIL: %s\n",m); fails++; } }
static const char *skip_spaces(const char *p)
{
    while (*p && isspace((unsigned char)*p)) p++;
    return p;
}
int main(void)
{
    check(strcmp(skip_spaces("  hi"), "hi") == 0, "skips leading spaces");
    check(strcmp(skip_spaces("hi"), "hi") == 0, "no leading spaces");
    check(strcmp(skip_spaces("\t\n hi"), "hi") == 0, "tabs and newlines count");
    check(strcmp(skip_spaces("   "), "") == 0, "all spaces lands on the NUL");
    check(strcmp(skip_spaces(""), "") == 0, "empty string");
    if (fails) { fprintf(stderr, "%d failed\n", fails); return 1; }
    puts("04_skip_spaces: all checks passed");
    return 0;
}
