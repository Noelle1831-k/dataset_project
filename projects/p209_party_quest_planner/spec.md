# Party Quest Planner — CLI Specification

A deterministic, tick-driven planning engine for role-playing party quests.
The engine reads whitespace tokenised commands from stdin, one per line, and
writes results to stdout. Blank lines are ignored. `QUIT` or end of input exits
with status 0. Every invalid request prints `ERR <CODE>` and processing
continues.

## World state

* `tick` — logical clock, starts at 0.
* `alerts` — total number of deadline warnings emitted.
* at most 64 members and 64 quests; each quest holds at most 6 members.
* members: `id`, `name`, `role`, `power`, `quest` (0 when idle).
* quests: `id`, `name`, `difficulty`, `deadline`, `tag`, `status`,
  `work`, `team`, `warned`, `done_tick`.

Roles are `TANK`, `HEAL`, `DPS`, `SCOUT` (case-insensitive input, stored upper
case). Names match `[A-Za-z_][A-Za-z0-9_]{0,23}`; tags match
`[A-Za-z][A-Za-z0-9_]{0,15}`.

## Commands

| Command | Form | Effect |
|---|---|---|
| `INIT` | `INIT` | Reset the whole world; prints `OK INIT`. |
| `MEMBER` | `MEMBER id name role power` | Create a member (`power` 1..1000). |
| `QUEST` | `QUEST id name difficulty deadline tag` | Create an open quest (`difficulty` 1..100, `deadline` 1..1000000). |
| `ASSIGN` | `ASSIGN qid mid` | Attach an idle member to an open quest. |
| `TICK` | `TICK n` | Advance the clock `n` (1..1000) ticks. |
| `EVAL` | `EVAL qid` | Compute the feasibility score in basis points. |
| `LIST` | `LIST QUESTS [tag]` / `LIST MEMBERS [role]` | Filtered listing. |
| `RANK` | `RANK k` | Top-`k` open quests by feasibility. |
| `STATS` | `STATS` | Aggregate counters and integer averages. |
| `UNDO` | `UNDO` | Revert the most recent successful mutation. |

## Tick semantics

For each advanced tick, in ascending quest id order:

1. Open quests with an assigned team gain `team_power` work points.
2. A quest completes when `work >= difficulty * 200`; its members become idle.
3. Otherwise, a quest whose `deadline` is lower than the new tick becomes
   `OVERDUE`, and its members become idle.
4. Otherwise, the first tick where `deadline - tick <= 3` raises one warning for
   that quest and increments `alerts`.

## Scoring

`need = difficulty * 100`; `ratio = min(6000, team_power * 6000 / need)`;
coverage awards 1000 per distinct role present (maximum 4000);
`score = min(10000, ratio + coverage)`. Hints: `READY` at 8000+,
`RISKY` at 5000+, `WEAK` otherwise.

`RANK` sorts open quests by score descending, then deadline ascending, then id
ascending.

## Error codes

`ERR SYNTAX`, `ERR ARG`, `ERR RANGE`, `ERR EXISTS`, `ERR NOTFOUND`,
`ERR CONFLICT`, `ERR CAPACITY`, `ERR STATE`, `ERR EMPTY_HISTORY`.

## Example

```
INIT
MEMBER 1 Ana TANK 500
MEMBER 2 Bo HEAL 400
QUEST 10 EmberGate 20 40 fire
ASSIGN 10 1
ASSIGN 10 2
EVAL 10
TICK 5
STATS
UNDO
QUIT
```
