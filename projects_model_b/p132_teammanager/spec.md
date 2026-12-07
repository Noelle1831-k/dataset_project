# TeamManager (Model-B)

A deterministic stdin/stdout management simulator. One command is read per line; blank lines are ignored.
Commands are whitespace separated, with `key=value` arguments. State is session-local and integer-only.

## Commands
- `INIT budget=<0..1000000> wage_cap=<1..100000>`
  Replaces the club with an empty roster, resets ticks, points, results and rollback history.
  Reply: `OK INIT budget=<b> wage_cap=<w>`
- `SIGN id=<1..16 chars> role=<GK|DEF|MID|FWD> rating=<0..100> wage=<1..10000> [form=<0..100>]`
  Contract fee is `wage*2 + rating*10`. Form defaults to 50. IDs are unique and total wages must fit the cap.
  Reply: `OK SIGN id=<id> role=<role> rating=<r> form=<f> wage=<w> fee=<fee> budget=<b>`
- `TRAIN id=<id> points=<1..10>` costs `points*75`; rating rises by `points`, form by `points*2`, both capped at 100.
  Reply: `OK TRAIN id=<id> points=<p> rating=<r> form=<f> cost=<c> budget=<b>`
- `MATCH opponent=<0..100> tactic=<ATTACK|BALANCED|DEFEND>`
  Requires at least three players. `power = (2*sum(rating) + sum(form)) // (3*n)`, adjusted by tactic
  (`ATTACK +6`, `BALANCED 0`, `DEFEND -5`). `margin = effective - opponent`.
  WIN at margin >= 8 (3000 reward, 3 points), DRAW at margin >= -8 (1000, 1), otherwise LOSS (0, 0).
  Reply: `OK MATCH tick=<t> result=<WIN|DRAW|LOSS> power=<p> effective=<e> margin=<m> tactic=<tac> reward=<r> points=<pts> budget=<b>`
- `ROLLBACK steps=<n>` restores the snapshot before the n-th most recent mutation.
  Reply: `OK ROLLBACK steps=<n> tick=<t> budget=<b> players=<n> points=<p>`
- `REPORT scope=summary` emits one statistics line.
- `REPORT scope=squad [role=<role>] [min_rating=<0..100>] [sort=<id|rating|wage|form>] [order=<asc|desc>] [limit=<1..50>]`
  Emits a header then one `PLAYER ...` line per selected player. Defaults are `sort=id order=asc limit=50`.
- `REPORT scope=leaders [limit=<1..20>]` ranks by rating desc, form desc, id asc. Default limit 3.
  Emits a header then one `RANK ...` line per selected player.
- `EXIT` (or EOF) stops with status 0.

## Errors and recovery
Every invalid command prints exactly `ERR <CODE>` and processing continues. Codes: `SYNTAX`, `UNKNOWN_CMD`,
`BAD_ARG`, `NO_INIT`, `DUP_ID`, `WAGE_CAP`, `BUDGET`, `EMPTY`, `NOT_FOUND`, `NO_HISTORY`.
Negative integers, zero where disallowed, unknown fields and malformed tokens are `BAD_ARG` or `SYNTAX`.
