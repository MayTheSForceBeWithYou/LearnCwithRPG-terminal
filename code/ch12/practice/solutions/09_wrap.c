#include <stdio.h>
#include <string.h>
#include <ctype.h>
static int fails;
static void check(int c, const char *m){ if(!c){ fprintf(stderr,"FAIL: %s\n",m); fails++; } }
enum { MAX_LINES = 8, LINE_LEN = 16 };

/* The pieces from drills 04, 05, 07 and 08, composed. */
static const char *skip_spaces(const char *p)
{
    while (*p && isspace((unsigned char)*p)) p++;
    return p;
}
static int word_length(const char *p)
{
    int n = 0;
    while (p[n] && !isspace((unsigned char)p[n])) n++;
    return n;
}
static int fits(int col, int word_len, int width)
{
    if (col == 0) return word_len <= width;
    return col + 1 + word_len <= width;
}
static int append_word(char *line, int col, const char *word, int word_len)
{
    if (col > 0) line[col++] = ' ';
    memcpy(line + col, word, (size_t)word_len);
    col += word_len;
    line[col] = '\0';
    return col;
}

static int wrap(const char *text, int width, char lines[MAX_LINES][LINE_LEN])
{
    int line = 0, col = 0;
    if (width < 1) width = 1;
    if (width > LINE_LEN - 1) width = LINE_LEN - 1;
    lines[0][0] = '\0';
    for (;;) {
        text = skip_spaces(text);
        if (*text == '\0' || line >= MAX_LINES) break;
        int wlen = word_length(text);
        if (col > 0 && !fits(col, wlen, width)) {
            line++;
            col = 0;
            if (line >= MAX_LINES) break;
            lines[line][0] = '\0';
        }
        /* A word longer than the width is truncated to the width. */
        int take = wlen > width ? width : wlen;
        col = append_word(lines[line], col, text, take);
        text += wlen;
    }
    return col > 0 ? line + 1 : line;
}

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
