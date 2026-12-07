# Dungeon Puzzler — Deterministic Run Engine (Model B)

Pure `stdin -> stdout` line protocol. Blank lines are ignored. Every response line is
canonical and integer-exact. Invalid input never crashes: the engine prints
`ERR ...` and keeps running (exit code stays 0). `EXIT`, `QUIT` and EOF stop the loop.

## State

A run is a player plus an indexed set of puzzle rooms.

Player fields: `maxhp`, `focus_cap`, `hp`, `focus`, `score`, `turns`, `initialized`.
Room fields: `id`, `tier` (1..5), `reward` (10..900), `cost` (1..25),
`state` (`LOCKED` / `OPEN` / `SOLVED`), `hints` (0..5), `payout`.

Room capacity is 128; journal capacity is 128 snapshots (oldest snapshot is dropped
once full).

## Commands

| Command | Arguments | Meaning |
|---|---|---|
| `INIT` | optional `maxhp` (10..1000, default 100), `focus` (1..200, default 20) | Reset run, journal cleared. |
| `ROOM` | required `id` (1..12 chars `[A-Za-z0-9_-]`), `tier`, `reward`, `cost` | Register a LOCKED puzzle room. |
| `ENTER` | required `room` | Pay `cost` focus, room becomes OPEN. |
| `HINT` | required `room` | Pay 3 focus, `hints += 1` (max 5). |
| `SOLVE` | required `room` | Payout `(reward*100)/(100+25*hints)` floor, room becomes SOLVED, focus +2 (capped), hp +2*tier (capped). |
| `ROLLBACK` | required `n` (1..1000) | Restore the snapshot `n` mutations back. |
| `FILTER` | optional `state`, `tier`, `minreward`, `id`, `sort` (`id`/`reward`/`tier`), `k` (0..1000) | Sorted predicate listing. |
| `STATS` | none | Run counters plus payout metrics. |
| `EXIT` / `QUIT` | none | Stop, print `OK BYE`. |

## Output shapes

```
OK INIT maxhp=100 focus=20 hp=100
OK ROOM id=R1 tier=2 reward=120 cost=4
OK ENTER id=R1 focus=16
OK HINT id=R1 hints=1 focus=13
OK SOLVE id=R1 payout=96 score=96 solved=1
OK ROLLBACK n=2 reverted=2 turns=7
OK FILTER count=3
ROW id=R1 tier=2 reward=120 state=OPEN hints=0 payout=0
OK STATS rooms=3 solved=1 open=1 locked=1 score=96 turns=9 hp=100 maxhp=100
METRIC count=1 mean_x100=9600 median=96 p90=96 max=96 min=96
ERR <CODE> <detail>
```

Sorting rules: `id` ascending (byte order); `reward` descending then id ascending;
`tier` descending then reward descending then id ascending. `k` caps the row count.

Metrics are computed over solved room payouts only: `mean_x100 = sum*100/count`,
median is the middle element (floor average of the two middles when even), and
`p90` uses index `(count-1)*90/100`.

## Error codes

`ERR SYNTAX bad_token`, `ERR SYNTAX dup_key=<k>`, `ERR SYNTAX unknown_key=<k>`,
`ERR SYNTAX missing_key=<k>`, `ERR SYNTAX unknown_cmd=<CMD>`, `ERR SYNTAX too_many_tokens`,
`ERR SYNTAX extra_arg`, `ERR ARG <k>`, `ERR STATE not_init`, `ERR ROOM_LIMIT`,
`ERR DUP id=<id>`, `ERR NO_ROOM id=<id>`, `ERR ROOM_STATE id=<id> state=<S>`,
`ERR FOCUS need=<cost> have=<focus>`, `ERR HINT_LIMIT id=<id>`,
`ERR ROLLBACK_RANGE n=<n> available=<avail>`.
