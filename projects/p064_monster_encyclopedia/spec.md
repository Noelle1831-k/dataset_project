# Monster Encyclopedia — CLI Specification

Deterministic line protocol on stdin/stdout. One command per line, tokens separated by
spaces. Blank lines are ignored. `QUIT` or EOF terminates with exit code 0. Every
invalid command prints a single line `ERR <CODE>` and never changes state.

## Entities

A monster record is `id name family tier hp atk def reward weakness defeated`.
`id` in 1..9999, unique. `name`/`family`/`weakness` are word tokens
(`[A-Za-z0-9_]`, name <= 31 chars, family <= 15, weakness <= 15).
`tier` 1..10, `hp` 1..99999, `atk` 0..9999, `def` 0..9999, `reward` 0..9999.
Capacity is 200 records. Derived threat score (non-negative integer):

    threat = atk * 3 + def * 2 + tier * 10 + hp / 10      (integer division)

## Commands

- `ADD <id> <name> <family> <tier> <hp> <atk> <def> <reward> <weakness>`
  -> `OK ADD <id> <threat>`
- `UPDATE <id> <field> <value>` where field is one of
  `name family tier hp atk def reward weakness`
  -> `OK UPDATE <id> <field> <value>`
- `DEFEAT <id>` -> `OK DEFEAT <id> <reward> <total_reward>`; total_reward is the
  running sum of rewards over every successful defeat since the last state reset.
- `QUERY <id>` -> `MONSTER <id> <name> <family> <tier> <hp> <atk> <def> <reward>
  <weakness> <defeated> <threat>` where defeated is 0 or 1.
- `SEARCH <family|*> <minTier> <maxTier> <sort> <limit>`
  sort in `threat reward tier name id`; limit 0 means "all", otherwise 1..200.
  -> `SEARCH <matched> <shown>` then one `ROW <id> <name> <family> <tier> <reward> <threat>`
  per emitted row.
- `STATS [family]` -> `STATS <count> <defeated> <reward_total> <mean> <median> <max> <min> <top_family>`
  over all monsters or over the given family. `reward_total` sums rewards of defeated
  monsters in scope. mean and median are floor integer values (median is the lower
  median). Empty scope prints zeros and `NONE` as top_family.
- `UNDO` -> `UNDO <op> <id> <remaining>` for the most recent successful mutation;
  history holds at most 64 entries, oldest dropped. Empty history -> `ERR UNDO`.
- `QUIT` -> exit 0.

## Ordering rules

`threat`: threat desc, then id asc. `reward`: reward desc, then id asc.
`tier`: tier desc, reward desc, then id asc. `name`: name asc, then id asc.
`id`: id asc. `top_family`: highest count, ties resolved by lexicographically smaller
family name.

## Error codes

`ARG` malformed token/arity, `DOMAIN` numeric out of range, `DUP` duplicate id,
`NOENT` unknown id, `FULL` capacity reached, `FIELD` unknown update field,
`ALREADY` monster already defeated, `UNDO` empty undo history, `CMD` unknown command.
