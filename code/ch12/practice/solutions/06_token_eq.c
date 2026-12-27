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
static int tokens_equal(const char *a, const char *b)
{
    a = skip_spaces(a); b = skip_spaces(b);
    while (*a && *b) {
        while (*a && !isspace((unsigned char)*a) && *b && !isspace((unsigned char)*b)) {
            if (*a != *b) return 0;
            a++; b++;
        }
        if ((*a && !isspace((unsigned char)*a)) || (*b && !isspace((unsigned char)*b)))
            return 0;
        a = skip_spaces(a); b = skip_spaces(b);
    }
    return *a == '\0' && *b == '\0';
}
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
