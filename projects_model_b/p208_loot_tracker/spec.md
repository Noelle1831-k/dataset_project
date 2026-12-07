# Loot Tracker — Model B Specification

Deterministic `stdin` -> `stdout` CLI engine for tracking RPG loot. No clocks, no RNG,
no file I/O. Every line is one command; blank lines are ignored; `EOF`, `EXIT` and
`QUIT` terminate with exit code `0`. Every invalid input prints exactly one
`ERR <CODE>` line and still exits `0`.

## Line grammar

```
CMD key=value key=value ...
```

Tokens are whitespace separated. A token must contain exactly one `=`, a key of at
most 16 ASCII characters matching `[a-z][a-z_]*`, and a non-empty value of at most 24
characters drawn from `[A-Za-z0-9_-]`. Integer literals accept an optional sign and at
most 9 digits; longer forms are `BAD_ARG`. Keys are case sensitive; command words are
case insensitive and normalized to upper case.

## Constants

| Constant | Value |
|---|---|
| `CAPACITY` | 64 items |
| `QTY_MIN..QTY_MAX` | 1 .. 999 |
| `VALUE_MIN..VALUE_MAX` | 1 .. 100000 |
| `EXPIRES_MAX` | 1000000 (0 = never expires) |
| `CLOCK_MAX` | 1000000 |
| `CATEGORIES` | `WEAPON ARMOR POTION MATERIAL QUEST MISC` |
| `STATUS` | `ACTIVE`, `EXPIRED` |

An item is `EXPIRED` when `expires != 0 and expires <= clock`, otherwise `ACTIVE`.

## Commands

### REGISTER id= cat= qty= value= [expires=]
Insert a new item. Success: `OK REGISTER id=<id> total=<size>`.
Errors: `SYNTAX`, `BAD_ARG`, `DUP_ID`, `CAPACITY`.

### UPDATE id= [qty=] [value=] [expires=]
At least one mutable field is required. Success:
`OK UPDATE id=<id> qty=<q> value=<v> expires=<e>`. Errors: `SYNTAX`, `BAD_ARG`, `NOT_FOUND`.

### REMOVE id=
Success: `OK REMOVE id=<id> total=<size>`. Errors: `SYNTAX`, `NOT_FOUND`.

### TICK n=
Advance the clock by `n` (0..1000000). Success: `OK TICK now=<clock>`.
Errors: `SYNTAX`, `BAD_ARG` (also when `clock + n > 1000000`).

### ROLLBACK n=
Revert the last `n` journaled mutations (create / update / remove) in reverse order.
`n` must be 1..64 and must not exceed the journal depth. Success:
`OK ROLLBACK n=<n> total=<size>`. Errors: `SYNTAX`, `BAD_ARG`, `NO_HISTORY`.

### FILTER [cat=] [min_qty=] [max_value=] [status=]
All predicates are conjunctive; an absent predicate matches everything. Items are
emitted in ascending `id` order:

```
OK FILTER count=<k>
ITEM id=<id> cat=<cat> qty=<qty> value=<value> expires=<expires> status=<status>
```

`count=0` is not an error. Errors: `SYNTAX`, `BAD_ARG`.

### LEADERBOARD k= [by=value|qty|total]
`total` is `qty * value`. Descending score, ties broken by ascending `id`.
`k` is 1..64. Output:

```
OK LEADERBOARD k=<k> shown=<m>
RANK pos=<i> id=<id> score=<score>
```

Errors: `SYNTAX`, `BAD_ARG`, `EMPTY`.

### REPORT
Aggregate over every item. Success (single line):

```
OK REPORT count=<c> qty=<tq> value=<tv> mean=<m> median=<md> p90=<p90> expired=<e> active=<a>
```

`mean = total_value // count`; `median` = middle value, or floor average of the two
middle values for even counts; `p90` uses zero-based index `(count-1)*9 // 10` of the
ascending value array. Errors: `EMPTY`.

### INSPECT id=
`OK INSPECT id=<id> cat=<cat> qty=<qty> value=<value> expires=<expires> status=<status> total=<qty*value>`
Errors: `SYNTAX`, `NOT_FOUND`.

### EXIT / QUIT
No output, exit `0`, remaining lines ignored.

## Error codes

`SYNTAX`, `BAD_ARG`, `DUP_ID`, `NOT_FOUND`, `CAPACITY`, `NO_HISTORY`, `EMPTY`, `UNKNOWN_CMD`,
`INTERNAL`. Unknown command words produce `ERR UNKNOWN_CMD`. Unknown keys produce
`ERR BAD_ARG`. Extra positional tokens produce `ERR SYNTAX`.

## Module layout (identical responsibilities per language)

1. `lexer` — tokenizer, key=value decoder, integer/identifier/enum bound checks.
2. `domain` — `Item` entity, category & status constants, builders and invariants.
3. `registry` — indexed repository, insert/update/delete, size & sequence counters.
4. `ops` — stateful command operations and policy rules (capacity, clock, thresholds).
5. `journal` — mutation log with before-images and reverse replay.
6. `search` — predicate evaluation, ordering and top-K leaderboard.
7. `metrics` — rollups (mean/median/p90/expired split) and output formatters.
8. `main` — command table router and the `stdin` loop.
