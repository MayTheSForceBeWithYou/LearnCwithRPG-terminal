CC = gcc
CFLAGS = -std=c17 -Wall -Wextra -Wpedantic -g
DRILLS = 01_strlen_sizeof 02_snprintf_trunc 03_safe_copy 04_skip_spaces \
         05_word_length 06_token_eq 07_fits 08_append_word 09_wrap \
         10_wrap_edges
.PHONY: all clean
all: $(DRILLS)
%: %.c
	$(CC) $(CFLAGS) -o $@ $<
clean:
	rm -f $(DRILLS) *.o
