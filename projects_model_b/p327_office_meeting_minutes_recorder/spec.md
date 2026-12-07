# Office Meeting Minutes Recorder (Model-B)

A deterministic, headless, stdin/stdout line-protocol engine for maintaining
meeting minutes. Blank input lines are ignored. `EXIT`, `QUIT`, or EOF ends
the process with status 0. Invalid requests print exactly one `ERR <CODE>` line
and do not terminate the process.

## Record and canonical output

Statuses form the forward-only lifecycle `draft -> held -> closed`.
Every successful mutation increments `version`, beginning at 1.

Computed effectiveness (integer, non-negative floor division):

    score = (600*actions + 400*decisions + 25*attendees) * 1000 // (duration + 30)

Canonical record rendering, in this fixed field order:

    id=<id> title=<title> dept=<dept> owner=<owner> date=<YYYYMMDD>
    duration=<minutes> attendees=<n> actions=<n> decisions=<n>
    status=<draft|held|closed> version=<n> score=<n>

## Commands

* `REGISTER id=<id> title=<token> dept=<token> date=<YYYYMMDD>
  duration=<1..1440> attendees=<1..500> [owner=<token>]
  [actions=<0..100000>] [decisions=<0..100000>]`
  Creates a draft record. Reply: `OK REGISTER id=<id> version=1`.
* `UPDATE id=<id> <field>=<value> ...`
  Amends one or more mutable fields (`title`, `dept`, `owner`, `date`,
  `actions`, `decisions`, `duration`, `attendees`, `status`). A closed record
  is immutable. Status changes must move exactly one step forward.
  Reply: `OK UPDATE id=<id> version=<n>`.
* `REMOVE id=<id>` Permanently removes an active record. Reply:
  `OK REMOVE id=<id>`.
* `ROLLBACK id=<id> [steps=<1..10>]` Reverts the most recent `steps`
  mutations for that record, restoring pre-mutation snapshots. Reply:
  `OK ROLLBACK id=<id> version=<n>`, or
  `OK ROLLBACK id=<id> state=absent version=0`.
* `FILTER [id=] [dept=] [owner=] [status=] [date_from=] [date_to=]
  [min_duration=] [max_duration=] [min_actions=]`
  Prints `OK FILTER count=<n>` and sorted `ROW <record>` lines
  (date ascending, then id ascending).
* `LEADERBOARD metric=<score|density|attendance|duration> k=<1..20>
  [dept=<token>]` Ranks active records descending by the metric with id
  ascending as the tie-break. Replies with `OK LEADERBOARD metric=<m>
  count=<n>` and `RANK rank=<r> id=<id> value=<v>`.
* `REPORT [filters accepted by FILTER]` Prints `OK REPORT count=<n>` with
  integer `total_duration`, `avg_duration`, `median_duration`,
  `p90_duration`, `actions`, `decisions`, `avg_score`, plus `TOP id=<id>
  score=<n>` when non-empty. The 90th percentile uses nearest-rank.
* `INSPECT id=<id>` Prints `OK INSPECT <record> journal=<snapshot-depth>`.

## Validation and error codes

Identifiers/names are 1..32 ASCII tokens (`A-Z a-z 0-9 _ - .`), with ids
capped at 16 characters. Dates are valid calendar dates in 2000..2099.
Error codes: `SYNTAX`, `ARG`, `RANGE`, `DUPLICATE`, `NOTFOUND`, `LOCKED`,
`TRANSITION`, `EMPTY`.

Arithmetic is exact integer arithmetic on non-negative values. Percentiles
and means use floor division. Ordering is stable and fully specified.
