#include <stdio.h>
#include <string.h>
#include <ctype.h>
static int fails;
static void check(int c, const char *m){ if(!c){ fprintf(stderr,"FAIL: %s\n",m); fails++; } }
/* TODO: true if a and b have same sequence of whitespace-separated tokens.
   Drill 04's skip_spaces is the first move, twice over. */
static int tokens_equal(const char *a, const char *b);

int main(void)
{
    check(tokens_equal("one two three", "one  two   three") == 1, "extra spaces");
    check(tokens_equal("a b", "a c") == 0, "different");
    check(tokens_equal("hi", "hi") == 1, "same");
    check(tokens_equal("a", "ab") == 0, "prefix is not equal");
    check(tokens_equal("hi ", "hi") == 1, "trailing space");
    check(tokens_equal("", "") == 1, "both empty");
    check(tokens_equal("", "hi") == 0, "empty vs word");
    if (fails) { fprintf(stderr, "%d failed\n", fails); return 1; }
    puts("06_token_eq: all checks passed");
    return 0;
}
