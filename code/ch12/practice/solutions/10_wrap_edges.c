#include <stdio.h>
#include <string.h>
#include <ctype.h>
static int fails;
static void check(int c, const char *m){ if(!c){ fprintf(stderr,"FAIL: %s\n",m); fails++; } }
enum { MAX_LINES = 8, LINE_LEN = 16 };

/* Same pieces, same loop as drill 09. The edge cases were already
   handled by the shape of the loop; this drill is where you prove it. */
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
