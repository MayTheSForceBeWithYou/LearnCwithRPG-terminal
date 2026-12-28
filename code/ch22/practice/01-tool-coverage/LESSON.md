# 01 — Tool coverage (what memcheck/ASan can see)

A sanitizer or `valgrind` memcheck can only report bugs on paths that
**execute**. "The test suite is clean" and "the program is clean" are
different claims when the suite never calls the buggy function.

This drill encodes that surprise directly: `test_suite_path` never touches
an intentionally uninitialised field, while `covered_path` does — so
`make valgrind` can stay clean on one path while the other is dirty. You get
the same "wait, the tests pass but the game crashes under memcheck" moment
without ever touching production `entity_create_player`'s real `memset`.

## What this lesson asks of you

Read the coverage distinction. Then open `TASK.md`, leave the intentional
bug in `buggy_create` as designed, and make sure `make check` still passes
its harness while you can explain which path tools can see.

## Foundations — quiet tools vs covered bugs

| Path | Calls `buggy_create`? | What tools can say |
| ---- | --------------------- | ------------------ |
| `test_suite_path` | No (uses a memset'd stand-in) | Quiet — like `run_tests` |
| `covered_path` | Yes, then reads `ready` | Can see the uninitialised use |

Production keeps `memset` (or equivalent full initialisation). The drill
keeps an intentional gap so you can *reason* about coverage without leaving
the game weaker.

## Worked example

**Step 1 —** `test_suite_path` passes and never touches the buggy creator.

**Step 2 —** `covered_path` constructs via `buggy_create` and reads `ready`
(analogous to party code clamping `hp`/`mp`).

Optional (if `valgrind` is installed): run `./tool_coverage` under memcheck
once you understand which path executes, to see the same report the real
game would give on the equivalent bug.

## Check yourself

1. Why can a clean `make valgrind` on tests coexist with a dirty game path?
2. What does ASan often say about the same class of bug compared to memcheck
   with `--track-origins=yes`? (Chapter body contrasts them.)
3. Where should the lasting fix live — drill or `entity_create_player`?

## Key takeaways

- Tools report executed paths only.
- Clean tests ≠ clean program.
- Keep production `memset`; rehearse coverage in this folder.

## Lookup

- Chapter 22 hunt / Common errors
- `valgrind --track-origins=yes`; ASan limits on uninit

Now open `TASK.md`.
