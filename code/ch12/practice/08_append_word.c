#include <stdio.h>
#include <string.h>
static int fails;
static void check(int c, const char *m){ if(!c){ fprintf(stderr,"FAIL: %s\n",m); fails++; } }
/* TODO: append the word_len characters at word to line, which already
   holds col characters. If the line is not empty, put one space before
   the word. Always NUL-terminate. Return the new line length.
   The caller guarantees the result fits; your job is the bookkeeping.
   Note word is not necessarily NUL-terminated -- copy exactly
   word_len characters, no more. */
static int append_word(char *line, int col, const char *word, int word_len);

int main(void)
{
    char line[16] = "";
    int col = append_word(line, 0, "hello", 5);
    check(col == 5, "col after first word");
    check(strcmp(line, "hello") == 0, "first word, no leading space");
    col = append_word(line, col, "brave", 5);
    check(col == 11, "col after second word");
    check(strcmp(line, "hello brave") == 0, "one space between words");

    char partial[16] = "";
    col = append_word(partial, 0, "hello world", 5);
    check(col == 5 && strcmp(partial, "hello") == 0,
          "copies word_len chars, not the whole string");
    if (fails) { fprintf(stderr, "%d failed\n", fails); return 1; }
    puts("08_append_word: all checks passed");
    return 0;
}
