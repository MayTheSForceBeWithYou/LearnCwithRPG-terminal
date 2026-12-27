#include <stdio.h>
#include <string.h>
#include <ctype.h>
static int fails;
static void check(int c, const char *m){ if(!c){ fprintf(stderr,"FAIL: %s\n",m); fails++; } }
enum { MAX_LINES = 8, LINE_LEN = 16 };
/* TODO: same wrap as drill 09, with the assumptions removed:
   - empty or all-whitespace text returns 0 lines
   - leading, trailing and repeated whitespace collapses
   - a word longer than width is truncated to width on its own line
   - never return more than MAX_LINES lines; extra text is dropped
   - width is clamped to what a line can hold (LINE_LEN - 1)
   Start from your drill 09 solution and harden it. */
static int wrap(const char *text, int width, char lines[MAX_LINES][LINE_LEN]);

int main(void)
{
    char lines[MAX_LINES][LINE_LEN];
    int n = wrap("", 10, lines);
    check(n == 0, "empty text, no lines");

    n = wrap("   ", 10, lines);
    check(n == 0, "all whitespace, no lines");

    n = wrap("  hello   brave  world  ", 10, lines);
    check(n == 3, "extra whitespace collapses");
    check(strcmp(lines[0], "hello") == 0, "line 0");
    check(strcmp(lines[1], "brave") == 0, "line 1");
    check(strcmp(lines[2], "world") == 0, "line 2");

    n = wrap("abcdefghij kl", 10, lines);
    check(n == 2, "word exactly as wide as the line");
    check(strcmp(lines[0], "abcdefghij") == 0, "exact-width word kept whole");
    check(strcmp(lines[1], "kl") == 0, "next word on its own line");

    n = wrap("abcdefghijklmnop qr", 10, lines);
    check(n == 2, "word longer than width");
    check(strcmp(lines[0], "abcdefghij") == 0, "truncated to width");
    check(strcmp(lines[1], "qr") == 0, "following word still placed");

    n = wrap("a a a a a a a a a a", 1, lines);
    check(n == MAX_LINES, "stops at MAX_LINES");
    check(strcmp(lines[MAX_LINES - 1], "a") == 0, "last line filled");

    n = wrap("hello brave world", 100, lines);
    check(n == 2, "width clamped to what a line can hold");
    check(strcmp(lines[0], "hello brave") == 0, "clamped line 0");
    check(strcmp(lines[1], "world") == 0, "clamped line 1");

    if (fails) { fprintf(stderr, "%d failed\n", fails); return 1; }
    puts("10_wrap_edges: all checks passed");
    return 0;
}
