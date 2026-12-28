# Chapter 12 practice — strings, snprintf, wrap

Standalone. No ncurses. Drills 01–03 are the string basics from the
chapter spotlight. Drills 04–08 each isolate one piece of word
wrapping; 09 assembles them into a wrap loop; 10 hardens it against
the edge cases. Do them in order — each one is a piece the later
ones assume you have.

| Drill | The one idea |
|---|---|
| `01_strlen_sizeof` | `sizeof` counts the NUL, `strlen` doesn't |
| `02_snprintf_trunc` | `snprintf` always terminates; its return is the would-be length |
| `03_safe_copy` | bounded copy that truncates instead of overflowing |
| `04_skip_spaces` | move a cursor past whitespace |
| `05_word_length` | measure a word without copying it |
| `06_token_eq` | walk two strings token by token |
| `07_fits` | decide whether a word fits, separating space included |
| `08_append_word` | append a word and track the line length |
| `09_wrap` | the loop: skip, measure, decide, append or break |
| `10_wrap_edges` | empty text, long words, running out of lines |

## Before drill 09: wrap by hand

Word wrap is a decision repeated once per word, and it is easier to
see on paper than in code. Worked example — `"hello brave world"` at
width 10:

```
hello
brave
world
```

`"hello brave"` is 11 characters, one over, so each word ends up
alone. Now do these two by hand before you write any of drill 09:

- `"a bb ccc dddd"` at width 6
- `"one two three four"` at width 7

Then say the rule out loud, in plain English: what do you check for
each word, and what do you have to remember between one word and
the next? If the rule fits on an index card, you have the loop.
Drills 04, 05, 07 and 08 are its moving parts.

<details>
<summary>By-hand answers</summary>

`"a bb ccc dddd"` at width 6 → `a bb` / `ccc` / `dddd`.
`"one two three four"` at width 7 → `one two` / `three` / `four`
(`one two` fills the width exactly, and exact fits count).

</details>

## Running

```bash
cd code/ch12/practice
make && ./01_strlen_sizeof && ./02_snprintf_trunc && ./03_safe_copy \
  && ./04_skip_spaces && ./05_word_length && ./06_token_eq \
  && ./07_fits && ./08_append_word && ./09_wrap && ./10_wrap_edges
make clean
```

Drills do not compile until you write the TODO function — that is
deliberate. Solutions are in `solutions/`; look only after a real
attempt.

## Two ways to wrap

The game's `dialog.c` wraps by slicing `width` characters and backing
up to the last space, splitting a word that is longer than the line
and paging when it runs out of lines. These drills build the other
way: one word at a time, deciding before copying, truncating a word
that is longer than the width and stopping at `MAX_LINES`. For
ordinary text both produce the same lines. The pieces here — skip,
measure, decide, append — are the ones worth owning; `dialog.c` is
worth reading to see the same problem solved from the other end.
