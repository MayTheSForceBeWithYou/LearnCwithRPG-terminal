#include <stdio.h>
#include <string.h>
#include <ctype.h>
static int fails;
static void check(int c, const char *m){ if(!c){ fprintf(stderr,"FAIL: %s\n",m); fails++; } }
static int word_length(const char *p)
{
    int n = 0;
    while (p[n] && !isspace((unsigned char)p[n])) n++;
    return n;
}
int main(void)
{
    check(word_length("hello world") == 5, "stops at the space");
    check(word_length("hello") == 5, "stops at the NUL");
    check(word_length("hi\tthere") == 2, "tab ends a word");
    check(word_length("a b") == 1, "one-letter word");
    check(word_length("") == 0, "empty string, no word");
    if (fails) { fprintf(stderr, "%d failed\n", fails); return 1; }
    puts("05_word_length: all checks passed");
    return 0;
}
