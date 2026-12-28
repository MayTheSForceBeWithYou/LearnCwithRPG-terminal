# 02 — Loader invariants (validate at the boundary)

Known-spell menus treat the table as a **sorted prefix**: walk until level
exceeds the hero, then stop. That is O(prefix) and correct **only if** levels
are non-decreasing. An unknown effect name is a second boundary check — data
may select behaviour, not invent it.

Chapter 21's production loader keeps a sortedness check for that reason.
This folder rehearses the diagnosis with disposable fixtures instead of the
real spell table, so you can watch prefix and scan disagree without putting
the lasting loader at risk.

## What this lesson asks of you

Read why prefix≠scan on unsorted data. Then open `TASK.md` and complete the
TODOs so `make check` passes against `fixtures/`.

## Foundations — validate once, keep the hot path simple

| Check | Meaning |
| ----- | ------- |
| `is_sorted_by_level` | each level ≥ previous |
| `effect_known` | token ∈ {heal, damage, self_status, enemy_status, cure} |
| `validate_table` | reject unsorted or unknown; fill a reason string |
| `known_count_prefix` | stop at first too-high level (hot path) |
| `known_count_scan` | count all ≤ hero level (oracle for the lesson) |

On a sorted table, prefix and scan agree. On `fixtures/unsorted.txt`, they
disagree — the menu would show the wrong spell. That is the entire point of
keeping the production check.

## Worked example

**Step 1 — sorted fixture validates; prefix matches scan.**

**Step 2 — unsorted fixture fails `validate_table`; print the reason; note
prefix≠scan at hero level 2.**

Fixtures show the disagreement in isolation; the lasting loader's
sortedness check is how production avoids ever hitting it. Ship content
edits belong in `assets/`; invariant experiments belong here.

## Check yourself

1. If levels are unsorted, what does a prefix `known_count` assume that is
   false?
2. Why snprintf a reason at the boundary instead of only returning 0?
3. Why does keeping the sortedness check in production cost so little
   compared to what an unsorted table would silently get wrong?

## Key takeaways

- Validate-at-boundary; keep hot-path prefix counting simple.
- Unsorted data makes prefix≠scan — menus lie.
- Fixtures rehearse the failure; the sortedness check in production
  prevents it.

## Lookup

- Chapter 21 loader; `magic_known_count`
- Chapter 11: same fail-closed instinct for maps

Now open `TASK.md`.
