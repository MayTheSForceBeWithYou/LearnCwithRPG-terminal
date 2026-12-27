#include <stdio.h>
#include <string.h>
#include <ctype.h>
static int fails;
static void check(int c, const char *m){ if(!c){ fprintf(stderr,"FAIL: %s\n",m); fails++; } }
enum { MAX_LINES = 8, LINE_LEN = 16 };
/* TODO: wrap the words of text into lines[][], at most width
   characters per line, and return the number of lines.
   Words are separated by single spaces on a line. A word goes on
   the current line if it fits, otherwise it starts a new line.
   Never exceed width. Assume every word fits within width and the
   text needs at most MAX_LINES lines -- drill 10 removes those
   assumptions. Drills 04, 05, 07 and 08 are the pieces; this is
   the loop that repeats them. Before you code it, wrap the test
   cases by hand (see README) and say the rule out loud. */
static int wrap(const char *text, int width, char lines[MAX_LINES][LINE_LEN]);

int main(void)
{
    char lines[MAX_LINES][LINE_LEN];
    int n = wrap("hello brave world", 10, lines);
    check(n == 3, "hello brave world needs three lines at width 10");
    check(strcmp(lines[0], "hello") == 0, "line 0");
    check(strcmp(lines[1], "brave") == 0, "line 1");
    check(strcmp(lines[2], "world") == 0, "line 2");

    n = wrap("one two three four", 7, lines);
    check(n == 3, "exact fits still count as fitting");
    check(strcmp(lines[0], "one two") == 0, "one two fills width 7 exactly");
    check(strcmp(lines[1], "three") == 0, "three");
    check(strcmp(lines[2], "four") == 0, "four");

    n = wrap("hi", 10, lines);
    check(n == 1 && strcmp(lines[0], "hi") == 0, "single word, single line");
    if (fails) { fprintf(stderr, "%d failed\n", fails); return 1; }
    puts("09_wrap: all checks passed");
    return 0;
}
