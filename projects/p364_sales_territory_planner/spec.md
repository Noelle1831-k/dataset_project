# Sales Territory Planner CLI Specification

## Protocol
The engine reads one command per line from stdin and writes one result line per command.
Blank lines are ignored. `QUIT` or EOF terminates with exit code 0. Unknown commands and
invalid arguments print an `ERR <CODE>` line and do not terminate the process.

## Domain state
A territory has an id, region, segment, product, quota, assigned representative, revenue,
and customer count. Quotas are integers in `0..1000000000`; revenue is a non-negative
integer; customer counts are non-negative integers. Every successful mutating command
(`ADD`, `ASSIGN`, `UPDATE`, `RECORD`, `DELETE`) is undoable.

Tokens are non-empty ASCII identifiers of at most 24 characters, using letters, digits,
`_`, `-`, or `.`. Case is significant. Collection sizes: at most 256 live territories and
4096 history entries.

## Commands
### ADD `<id> <region> <segment> <product> <quota>`
Creates a territory with revenue 0, customers 0, representative `UNASSIGNED`. Errors:
`ERR SYNTAX`, `ERR ARG` (invalid token/range), `ERR EXISTS`.

### ASSIGN `<id> <rep>`
Assigns (or reassigns) the representative. Success: `OK ASSIGN <id> <rep>`.
Errors: `ERR SYNTAX`, `ERR ARG`, `ERR NOT_FOUND`.

### UPDATE `<id> <quota>`
Replaces the quota. Success: `OK UPDATE <id> <quota>`. Errors as for ASSIGN.

### RECORD `<id> <revenue_delta> <customer_delta>`
Adds non-negative deltas to revenue and customers. The resulting totals must not exceed
1000000000. Success: `OK RECORD <id> <new_revenue> <new_customers>`.

### DELETE `<id>`
Removes a live territory. Success: `OK DELETE <id>`. `ERR NOT_FOUND` if absent.

### UNDO
Reverses the most recent successful mutation. Success: `OK UNDO <kind> <id>` where kind is
the original command. `ERR EMPTY_HISTORY` when no entries remain.

### LIST `<region|ALL>`
Lists live territories. With `ALL`, every region is included; otherwise only the exact
region is included. Rows are ordered by region ascending, then id ascending:
`TERRITORY <id> <region> <segment> <product> <rep> <quota> <revenue> <customers> <attainment_bp>`
where `attainment_bp = floor(revenue * 10000 / quota)`, or 0 when quota is 0. Finish with
`END LIST <count>`.

### RANK `<k>`
Ranks territories by attainment basis points descending, then revenue descending, then id
ascending. Emit at most `k` rows (k in `0..1000`):
`RANK <position> <id> <rep> <attainment_bp> <revenue>`
Finish with `END RANK <count>`.

### STATS
For live territories emit, in order:
`COUNT <n>`, `REVENUE <total>`, `CUSTOMERS <total>`, `QUOTA <total>`,
`ATTAINMENT <total_revenue*10000/total_quota or 0>`,
`MEAN_REV <floor(total_revenue/n) or 0>`,
`MEDIAN_REV <integer median; lower middle for even counts>`,
`TOP_REGION <region with greatest revenue, tie: smaller region; NONE if empty>`,
`ASSIGNED <count>`, `UNASSIGNED <count>`.

## Error codes
`SYNTAX`, `ARG`, `EXISTS`, `NOT_FOUND`, `EMPTY_HISTORY`. All errors are written to stdout and
leave the process exit status at 0. Integer arithmetic is exact; no floating point is used.
