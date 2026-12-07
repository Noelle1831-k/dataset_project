# Sales Territory Manager (Model-B)

## Protocol
One command per input line. Tokens are separated by arbitrary whitespace; blank
lines are ignored. `EXIT` and `QUIT` terminate with status 0. Commands are
case-insensitive, key names are case-insensitive, region codes are folded to
uppercase, and all other identifiers are case-sensitive. Integers are unsigned
decimal values in `0..100000000`; target values must be at least 1.

Identifiers use `[A-Za-z0-9_-]`, length 1..16. Representative names use the same
characters, length 1..24. Regions use `[A-Za-z0-9-]`, length 2..8.

## Commands
`REGISTER <rep_id> <name> <region> <quota>`
Creates a representative. Quota is a non-negative integer (integer cents).
`OK REGISTERED <rep> <REGION> <quota>` or `ERR DUPLICATE`.

`ASSIGN <territory_id> <rep_id> <region> <potential> <target>`
Creates a territory, or replaces the rep/region/potential/target of an existing
territory while retaining its actual sales. New territory actual sales are 0.
`OK ASSIGNED <tid> <rep> <REGION> <potential> <target> <actual>` for creation;
`OK REASSIGNED ...` when replacing. Unknown rep => `ERR NOT_FOUND`.

`UPDATE <territory_id> <key=value>...`
At least one key from `region,rep,potential,target,actual,status`. Status is
`active` or `inactive`. Output:
`OK UPDATED <tid> <rep> <REGION> <potential> <target> <actual> <status>`.
Unknown territory/rep => `ERR NOT_FOUND`; malformed keys => `ERR ARG`.

`REMOVE <territory_id>` deletes a territory.
`OK REMOVED <tid>` or `ERR NOT_FOUND`.

`ROLLBACK <steps>` reverses the most recent territory mutations (ASSIGN,
UPDATE, REMOVE) in LIFO order. Steps is 0..1000. If more steps are requested
than are available, `ERR EMPTY` and nothing is changed.
`OK ROLLBACK <applied> <remaining_journal_entries>`.

`FILTER [key=value ...]`
Keys: `region`, `rep`, `status` (`active|inactive|all`, default active),
`min_potential`, `max_potential`, `min_score`, `max_score` (inclusive),
`sort` (`id|potential|target|actual|score`, default id),
`order` (`asc|desc`, default asc), `limit` (0..200, 0 means all).
Output:
`RESULT <shown_count>`
`<tid> <rep> <REGION> <potential> <target> <actual> <status> <score>` per row
`SUMMARY <count> mean_score=<floor mean> median_potential=<lower median> total_potential=<sum>`
Rows are ordered by the sort key and direction, with territory id ascending as
the final tie-breaker (except when id itself is the primary key). A limit is
applied after sorting, and SUMMARY describes the shown rows.

`LEADERBOARD <n> [region=<REGION>] [metric=score|actual|potential]`
Aggregates active territories by representative. Score is
`total_actual * 10000 / total_target` using non-negative floor division.
Output:
`LEADERBOARD <shown_count>`
`RANK <position> <rep> <score> <actual> <target> <potential> <territories>`
Ranking is descending by the chosen metric, then score, then rep id ascending.
n is 1..100. Region restricts the aggregation and is optional. Representatives
with no matching active territory are omitted.

## Errors
Any command failure prints exactly one `ERR <CODE>` line and the process keeps
running with exit code 0. Codes used: `SYNTAX`, `ARG`, `UNKNOWN`, `NOT_FOUND`,
`DUPLICATE`, `EMPTY`, `CAPACITY`.

## Arithmetic
Attainment score is basis points, `actual * 10000 / target` with floor division.
Mean score is `sum_score / count`. Median potential is the lower median of the
sorted values. No floating-point arithmetic is used.
