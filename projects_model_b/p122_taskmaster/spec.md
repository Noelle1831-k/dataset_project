# TaskMaster Model-B CLI

Line protocol: one command per line. Blank lines are ignored. `EXIT` or `QUIT`
ends the session with status 0. Every invalid line prints `ERR <CODE>` and the
session continues.

## Commands

- `ADD title=<word> pri=<1..5> dur=<1..1440> slot=<0..1439> [tag=<word>]`
  Creates a pending task and prints `OK ADD id=<id> rev=<revision>`.
- `UPDATE id=<id> [title=] [pri=] [dur=] [slot=] [tag=] [status=pending|done]`
  Changes at least one field and prints `OK UPDATE id=<id> rev=<revision>`.
- `REMOVE id=<id>` deletes a task and prints `OK REMOVE id=<id> rev=<revision>`.
- `FILTER [status=] [pri=] [tag=] [min_dur=] [max_dur=]`
  Prints `FILTER count=<n> total=<minutes>` then one `TASK ...` line per result,
  ordered by priority descending, slot ascending, id ascending.
- `SCHEDULE` greedily packs all pending tasks into `[0,1440)` by priority
  descending, duration ascending, requested slot ascending, id ascending.
  Prints `PLAN placed=<n> unplaced=<n> makespan=<end>` and then
  `SLOT start=<s> end=<e> id=<id> pri=<p>` ordered by start.
- `REPORT` prints count/status rollups plus integer mean, median, nearest-rank
  p90, and long-task count (`dur > 120`).
- `ROLLBACK steps=<n>` restores the state before the last `n` successful
  mutations. It prints `OK ROLLBACK steps=<n> rev=<revision>`.

## Rules

Task ids start at 1 and are monotonic on the current history path. Every
successful mutation adds a full state snapshot to the journal. Rollback truncates
that history. Error codes are `SYNTAX`, `ARG`, `NOT_FOUND`, `RANGE`, `EMPTY`,
and `LIMIT`. Numeric parsing is unsigned-decimal only. All arithmetic is exact
integer arithmetic; no floating point is used.
