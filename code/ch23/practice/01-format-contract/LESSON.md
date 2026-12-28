# 01 — Format attribute contract

A `printf`-style wrapper without `__attribute__((format(printf, m, n)))`
will happily compile a `%s`/int mismatch. At runtime, `vsnprintf` may treat
the int as a pointer — segfault, garbage, or (worst) nothing obvious. With
the attribute, gcc rejects the call at compile time.

This drill compares with/without the attribute via `make bad` and
`bad_call.c` — a side binary built two ways, so production `log_linef`
keeps its attribute the whole time.

## What this lesson asks of you

Read the contract. Then open `TASK.md`, run the good path (`make check`),
and study `make bad` outputs.

## Foundations — declare the contract next to the prototype

```c
static void log_linef(const char *fmt, ...)
    __attribute__((format(printf, 1, 2)));
```

Argument 1 is the format string; argument 2 is the first vararg — same
numbering idea as `printf`. GCC/Clang use that to type-check call sites.

| Build | Attribute | Intentional `%s` + int |
| ----- | --------- | ---------------------- |
| `make` / `make check` | On (good calls) | Not present — runs clean |
| `make bad` without attr | Off | Often compiles (exit 0) |
| `make bad` with attr | On | `-Werror=format` fails the compile |

## Worked example

**Step 1 —** `main.c` logs `hero hp=%d name=%s` correctly.

**Step 2 —** `bad_call.c` passes `int x` to `%s`. `make bad` prints both
compiler transcripts.

The cheap bug is the one that fails at compile time — `make bad` shows what
the same mismatch looks like without that safety net, so you never have to
remove it from a real wrapper to find out.

## Check yourself

1. Why doesn't plain `-Wformat` always catch mismatches on *your* wrapper
   without the attribute?
2. What are three runtime shapes of a `%s`/int slip?
3. Why does the attribute belong on every shipping `printf`-style wrapper,
   not just `log_linef`?

## Key takeaways

- Format attributes move mismatches to compile time.
- `make bad` is the reading exhibit; production keeps the attribute.
- The runtime miss without it is invisible until it isn't — that's the case
  for keeping the attribute on, always.

## Lookup

- Chapter 23 Common errors / `log_linef`
- GCC `format` attribute docs

Now open `TASK.md`.
