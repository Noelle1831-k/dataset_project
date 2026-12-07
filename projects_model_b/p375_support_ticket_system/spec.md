# Support Ticket System (Model B)

Line protocol on stdin/stdout. Blank lines are ignored. Unknown input exits 0 after `ERR ...`.
All successful mutations are reversible; `ROLLBACK` restores the prior registry state.

## Commands
- `REGISTER id=<id> agent=<agent> priority=<1..5> category=<billing|technical|account|feature|other>`
  Creates an OPEN ticket and prints `OK REGISTER id=<id> score=<n> status=OPEN`.
- `UPDATE id=<id> [agent=<a>] [priority=<p>] [status=<OPEN|WORKING|ESCALATED|RESOLVED|CLOSED>]`
  Requires at least one mutable field. Increments update count. When no status is supplied,
  auto-escalation applies at update thresholds: priority 5 -> 3, priority 4 -> 4.
- `REMOVE id=<id>` removes a ticket.
- `ROLLBACK [steps=<1..50>]` reverts that many state-changing operations (default 1).
- `FILTER [status=<s>] [agent=<a>] [priority=<p>] [category=<c>] [sort=id|agent|priority|score] [limit=<1..50>]`
  Prints `OK FILTER count=<n> avg=<n> max=<n> median=<n>` followed by matching TICKET rows.
- `LEADERBOARD [limit=<1..50>]` ranks agents by total score desc, resolved desc, tickets desc,
  then agent name asc; default limit 5.
- `INSPECT id=<id>` prints a detailed ticket row including `threshold`.
- `EXIT` or `QUIT` ends the process. EOF also exits 0.

## Numbers and errors
Scores are integers: `priority*20 + category_weight + status_weight`, where category weights are
billing=20, technical=30, account=10, feature=15, other=0 and status weights are
OPEN=0, WORKING=10, ESCALATED=25, RESOLVED=40, CLOSED=50. Means and even medians use floor division.
Errors print one of `ERR SYNTAX`, `ERR ARG`, `ERR NOT_FOUND`, `ERR EXISTS`, `ERR EMPTY`,
`ERR RANGE`, `ERR STATE`, `ERR COMMAND` and always leave exit status 0.
