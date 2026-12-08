# Security Monitor (Model B)

## Protocol

Read whitespace-separated `COMMAND key=value ...` records from stdin. Blank lines
are ignored. `EXIT` and `QUIT` finish with status 0. Every malformed request
prints one `ERR <CODE>` line and processing continues. Commands are
case-insensitive; field names are lowercase.

## Commands

- `REGISTER id=... ip=... zone=... kind=... risk=...` adds a node. `kind` is
  EDGE, CORE, DB, IOT, or USER; `risk` is an integer 0..1000. New nodes start
  OPEN and revisions start at zero.
- `UPDATE id=... [risk=...] [state=...]` changes risk and/or state. State is
  OPEN, ACKED, or SUPPRESSED. At least one optional field is required.
- `REMOVE id=...` deletes a node.
- `INSPECT id=...` prints one canonical node record with its revision.
- `FILTER [zone=..] [kind=..] [state=..] [minrisk=..] [maxrisk=..]
  [sort=id|risk|zone] [order=asc|desc] [limit=..]` scans the registry. The
  primary sort is reversed for `desc`, while equal primary keys break by id
  ascending. `limit=0` means unlimited.
- `REPORT` prints aggregate counts and exact-integer statistics over active
  nodes (SUPPRESSED nodes are inactive).
- `ROLLBACK rev=N` restores the complete registry snapshot at revision N and
  discards later revisions. Revision zero is the empty initial state.

Mutations commit a full snapshot and increment the revision. REGISTER and
UPDATE print an `ALERT` line when the resulting risk is at least 750 and the
node is not SUPPRESSED. Severity is HIGH from 750..899 and CRITICAL from 900.

## Canonical records

`NODE id=<id> ip=<ip> zone=<zone> kind=<kind> risk=<risk> state=<state> alert=<NONE|HIGH|CRITICAL>`

`FILTER matched=<n> shown=<n>` is followed by zero or more NODE records.

`REPORT nodes=N active=A suppressed=S critical=C high=H mean=M median=D p90=P min=MI max=MA rev=R`
uses floor division and a nearest-rank 90th percentile.

## Error codes

`SYNTAX`, `BAD_ARG`, `BAD_VALUE`, `EXISTS`, `NOT_FOUND`, `NO_REV`, `UNKNOWN_CMD`.
