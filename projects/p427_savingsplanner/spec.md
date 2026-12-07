# SavingsPlanner — Line Protocol Spec

Headless, deterministic savings-goal planner. Reads whitespace-separated
commands from stdin, one per line; blank lines are ignored; `QUIT` or EOF
terminates with exit code 0. All money values are integer **cents**. All
division is floor division on non-negative integers only. Invalid input never
crashes: it prints `ERR <CODE>` and processing continues.

## State

An account has: `id` (1..32 chars of `[A-Za-z0-9_-]`), `name` (1..32 chars),
`balance` (integer >= 0 cents), `target` (integer >= 0 cents). At most 256
accounts. History stack keeps at most 200 undo records.

`bps = target > 0 ? (balance * 10000) / target : (balance > 0 ? 10000 : 0)`

## Commands

| Command | Form | Success output |
|---|---|---|
| OPEN | `OPEN <id> <name> <target>` | `OK OPEN <id>` |
| DEPOSIT | `DEPOSIT <id> <amount>` | `OK DEPOSIT <id> <balance>` |
| WITHDRAW | `WITHDRAW <id> <amount>` | `OK WITHDRAW <id> <balance>` |
| SETGOAL | `SETGOAL <id> <target>` | `OK SETGOAL <id> <target>` |
| UNDO | `UNDO` | `OK UNDO <kind> <id>` |
| TOP | `TOP <k>` | `TOPLIST <n>` then `TOP <rank> <id> <bps> <balance>` |
| QUERY | `QUERY <prefix>` | `QLIST <n>` then `Q <id> <balance> <target> <bps>` |
| REPORT | `REPORT` | `REPORT accounts=<n> balance=<b> target=<t> met=<m> bps=<p>` |
| STATS | `STATS` | `STATS n=<n> min=<a> max=<b> mean=<c> median=<d>` |

Notes:
- `amount` must be a positive integer; `target` a non-negative integer
  (0 .. 100000000000 cents). `k` must be a positive integer.
- Progress is capped at 10000 bps (100%). `REPORT bps` is the integer mean of
  the per-account capped progress values.
- `WITHDRAW` fails with `ERR INSUFFICIENT` when `amount > balance`.
- `UNDO` reverts the most recent OPEN/DEPOSIT/WITHDRAW/SETGOAL, restoring the
  prior account snapshot (or deleting the account for an undone OPEN).
- `TOP` ranks by `bps` descending, then `balance` descending, then `id`
  ascending (lexicographic, byte order).
- `QUERY` lists accounts whose id starts with the prefix, id ascending.
  An empty prefix (`QUERY -`) matches all accounts; the literal token `-`
  means "all".
- `REPORT` counts `met` as accounts with `target > 0 && balance >= target`.
  `bps` is the integer mean of the per-account capped progress values.
- `STATS` median = middle element for odd `n`, floor average of the two
  middle elements for even `n`. `mean = total / n`. Empty store prints
  `STATS n=0 min=0 max=0 mean=0 median=0`.

## Error codes

`ERR SYNTAX` (wrong arity/unknown command), `ERR ARGS` (bad token/type),
`ERR NOTFOUND`, `ERR DUPID`, `ERR RANGE`, `ERR LIMIT`, `ERR INSUFFICIENT`,
`ERR UNDO_EMPTY`.

Parsing rules for integers: optional `+`/`-` sign followed by 1..18 digits;
anything else is `ERR ARGS`. Negative values for names/ids are `ERR ARGS`.
