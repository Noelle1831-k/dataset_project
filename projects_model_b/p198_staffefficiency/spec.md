# StaffEfficiency (Model-B)

Deterministic stdin/stdout management simulation. Employees have an integer
skill, morale and workload. Efficiency is exact basis points and no floating
point arithmetic is used anywhere.

## Commands

- `HIRE <id> <role> <skill>` creates an employee with morale 70 and load 0.
  Roles: `eng`, `sales`, `support`, `design`. Skill range 0..100.
- `ASSIGN <id> <units>` adds 1..100 workload, capped at 100.
- `FEEDBACK <id> <delta>` changes morale by -20..20, clamped to 0..100.
- `TRAIN <id> <gain>` raises skill by 1..20, clamped to 100, and adds 5 load.
- `ROLLBACK <steps>` restores snapshots taken before successful mutations.
  Extra steps restore everything available. Empty journal is `ERR EMPTY`.
- `FILTER role=<role|*> min_eff=<0..10000> order=<eff|skill|morale|id> limit=<1..50>`
  prints `LIST count=N` then ranked `ITEM` lines.
- `REPORT` prints team statistics; `REPORT id=<id>` prints one employee.
- `EXIT`, `QUIT` and EOF terminate successfully. Blank lines are ignored.

## Exact model

`eff = clamp((skill*60 + morale*40 - load*25), 0, 10000)`.

Load status: `OVERLOADED` at 100, `HIGH_LOAD` at 80..99, else `ACTIVE`.
Efficiency bands: ELITE >= 8000, STRONG >= 6000, STEADY >= 4000, RISK below.

Ordering is deterministic: `eff` descending then id ascending; `skill` descending,
then eff descending, then id; `morale` descending, then eff descending, then id;
`id` ascending. Ranks start at one.

Rollback restores the entire repository state recorded immediately before each
successful `HIRE`, `ASSIGN`, `FEEDBACK` or `TRAIN`. The journal retains the latest
200 snapshots.

## Output and errors

Successful mutations emit `OK <COMMAND> ... key=value ...`. Invalid input emits
exactly one `ERR <CODE>` line and processing continues. Error codes are
`ERR COMMAND`, `ERR SYNTAX`, `ERR ARG`, `ERR RANGE`, `ERR ROLE`, `ERR EXISTS`,
`ERR NOT_FOUND` and `ERR EMPTY`. The process exit status is always zero unless
the runtime itself fails.

`REPORT` statistics use integer floor mean, upper median (index `count//2` of
the sorted values), and count employees with load >= 80 and morale < 50.
