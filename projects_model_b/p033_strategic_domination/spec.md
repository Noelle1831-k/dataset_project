# Strategic Domination — Model-B CLI Contract

## Protocol
Read UTF-8 lines from stdin until EOF or `EXIT`/`QUIT`. Ignore blank lines.
Every command is whitespace-separated `KEY=value` pairs after the verb. Errors print
`ERR <CODE>` and keep the process alive with exit status 0. Blank output is allowed.
Limits: line 512 bytes, 12 pairs, ids/factions 1..16 chars.

## State
Campaign name defaults to `frontier`, round starts at 1. A territory has `id`,
`faction`, `terrain` (`plain|forest|hill|fort`), `troops` 0..9999, `supply`
0..9999, and `intel` 0..999. At most 96 live territories and 64 snapshots.
Score = troops*5 + supply*3 + intel*2 + bonus(plain=0, forest=40, hill=90, fort=160).
Status = `routed` when troops==0; else `strained` when supply<200; else `ready`.

## Commands
- `INIT [name=<token>]` resets territories, round=1, history to one empty snapshot.
  Output: `OK INIT name=<name> round=1 count=0`
- `REGISTER id=<id> faction=<f> terrain=<t> troops=<n> supply=<n> [intel=<n>]`
  Duplicate id is `ERR DUP`. Output: `OK REGISTER id=<id> count=<n>`
- `UPDATE id=<id> [troops=<n>] [supply=<n>] [intel=<n>] [terrain=<t>]` requires at
  least one field. Output: `OK UPDATE id=<id> score=<score> status=<status>`
- `ADVANCE id=<id> op=<assault|recon|fortify> [amount=<10..500>]` (default 100).
  `assault`: requires troops>=amount; troops-=amount; supply=min(9999,supply+2*amount).
  `recon`: requires supply>=amount//2; supply-=amount//2; intel=min(999,intel+amount//3).
  `fortify`: requires supply>=2*amount; supply-=2*amount; troops=min(9999,troops+3*amount).
  A failed resource check is `ERR STATE`; success increments round by one.
  Output: `OK ADVANCE id=<id> op=<op> amount=<n> round=<n> score=<s> status=<st>`
- `REMOVE id=<id>` output: `OK REMOVE id=<id> count=<n>`
- `ROLLBACK [steps=<1..64>]` (default 1) restores a post-mutation snapshot and
  truncates newer snapshots. Too few snapshots is `ERR EMPTY`.
  Output: `OK ROLLBACK steps=<n> round=<n> count=<n>`
- `REPORT scope=state|inspect|filter|rank|stats`
  * state: `STATE name=<n> round=<r> count=<c> history=<h>`
  * inspect + `id`: `TERRITORY id=.. faction=.. terrain=.. troops=.. supply=.. intel=.. score=.. status=..`
  * filter: optional `faction`, `terrain`, `min_troops`, `max_supply`, `min_score`,
    `sort=id|score|troops`, `limit=1..64`. Sorted ascending by chosen key, then id.
    Outputs `FILTER count=<k>` followed by `ROW id=.. faction=.. terrain=.. troops=.. supply=.. intel=.. score=.. status=..`
  * rank: optional `limit`; score desc, troops desc, id asc.
    Outputs `RANK count=<k>` then `RANK pos=<p> id=.. faction=.. score=..`
  * stats: `STATS count=.. factions=.. total_troops=.. total_supply=.. total_intel=.. avg_score=.. median_score=.. p90_score=.. top_faction=..`
    Averages are non-negative floor division; median is lower-middle `scores[(n-1)//2]`;
    p90 is `scores[((n-1)*9)//10]`; top faction maximizes total score, ties by name.

Mutating commands journal the resulting state; failed commands never do. INIT also
clears history. Snapshot overflow drops the oldest entry. Outputs use canonical
decimal integers and one trailing newline per printed line.
