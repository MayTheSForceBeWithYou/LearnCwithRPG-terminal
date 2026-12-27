#include <stdio.h>
static int fails;
static void check(int c, const char *m){ if(!c){ fprintf(stderr,"FAIL: %s\n",m); fails++; } }
/* TODO: true if a word of word_len characters fits on a line that
   already holds col characters, within the given width. Words on a
   line are separated by one space, so a non-empty line also needs
   room for that space. An empty line (col == 0) does not. */
static int fits(int col, int word_len, int width);

int main(void)
{
    check(fits(0, 5, 10) == 1, "fits on an empty line");
    check(fits(0, 10, 10) == 1, "exactly fills an empty line");
    check(fits(0, 11, 10) == 0, "longer than the width never fits");
    check(fits(5, 4, 10) == 1, "space plus word exactly fills the line");
    check(fits(5, 5, 10) == 0, "one character too many");
    check(fits(8, 1, 10) == 1, "last word lands exactly on the edge");
    check(fits(9, 1, 10) == 0, "no room for the space and the word");
    if (fails) { fprintf(stderr, "%d failed\n", fails); return 1; }
    puts("07_fits: all checks passed");
    return 0;
}
