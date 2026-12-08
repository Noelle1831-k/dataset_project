# SecureCam Model-B Specification

Headless stdin-to-stdout line protocol. Blank lines are ignored. Commands are
case-insensitive; identifiers and zones are normalized to lowercase; statuses,
kinds, and command names are normalized to uppercase. Every response is one
canonical output line (FILTER may emit a MATCH line followed by CAM lines). Invalid
input prints `ERR <CODE>` and never changes state. EXIT, QUIT, or EOF terminates
with status 0.

## Commands

REGISTER <id> <zone> <priority>
  Create a camera. Priority is 1..5. Initial status ONLINE, load 0, 0 events,
  0 alerts. Output: `OK REGISTER id=<id> zone=<zone> priority=<n>`

UPDATE <id> <status> <priority>
  Change status (ONLINE/OFFLINE/TAMPERED) and priority. Output:
  `OK UPDATE id=<id> status=<status> priority=<n> risk=<risk>`

EVENT <id> <severity> <kind>
  Record an event. Severity 1..5. Kinds: MOTION(1), NETWORK(2), ACCESS(3), TAMPER(5).
  Load increases by severity*weight (risk is capped at 1000). An alert increments
  when risk crosses level 100 upward. Output:
  `OK EVENT id=<id> severity=<n> kind=<KIND> risk=<risk> alerts=<n>`

REMOVE <id>
  Delete a camera. Output: `OK REMOVE id=<id>`

FILTER [zone=<zone|*>] [status=<status|*>] [minrisk=<0..1000>] [sort=<risk|id|events>] [top=<1..50>]
  Predicate filter. Defaults zone=*, status=*, minrisk=0, sort=risk, top=10.
  Risk order is descending risk then ascending id; id order ascending; events
  order descending events then ascending id. Output starts `MATCH count=<n>`, followed
  by `CAM id=.. zone=.. status=.. priority=.. risk=.. events=.. alerts=..`.

REPORT
  One aggregate line:
  `REPORT cameras=<n> online=<n> offline=<n> tampered=<n> events=<n> alerts=<n> meanrisk=<n> medianrisk=<n> p90risk=<n> highrisk=<n>`
  Mean and median use non-negative floor division; p90 is nearest-rank.
  highrisk counts cameras with risk >= 100.

ROLLBACK <steps>
  Revert the last <steps> successful mutations (REGISTER/UPDATE/EVENT/REMOVE);
  steps is 1..100. Output: `OK ROLLBACK steps=<n> remaining=<journal-depth>`

EXIT | QUIT
  Ignore remaining input and exit 0.

## Risk and errors

risk = min(1000, load + status_penalty + (priority-1)*3), where status penalties
are ONLINE=0, OFFLINE=40, TAMPERED=120. Event output updates the risk crossing
alert before reporting.

Error codes: ERR ARG_COUNT, ERR UNKNOWN_COMMAND, ERR BAD_ID, ERR BAD_ZONE,
ERR BAD_STATUS, ERR BAD_KIND, ERR BAD_PRIORITY, ERR BAD_NUMBER, ERR BAD_RANGE,
ERR BAD_KEY, ERR BAD_SORT, ERR DUPLICATE, ERR NOT_FOUND, ERR EMPTY, ERR RANGE.
