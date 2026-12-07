# Solar System Explorer — CLI contract

Pure stdin -> stdout engine. Every input line is one command; blank lines are
ignored; `QUIT` or end of input exits with status 0. All invalid input prints a
single `ERR <CODE>` line and the engine keeps running. All numbers are integers.

## Commands

- `INIT <shipId> <fuel> <hull>` — create a ship docked at `SOL`.
  id: 1..8 chars, first lowercase letter, rest lowercase letter/digit.
  fuel 0..9999, hull 1..100. Duplicate id -> `ERR DUP_ID`, 41st ship -> `ERR FULL`.
  Output: `INIT <id> pos=SOL fuel=<f> hull=<h>`
- `VISIT <shipId> <bodyCode>` — travel to a catalog body.
  cost = 0 for the current body, else `(delta*3)//100 + 1` where delta is the
  absolute distance difference. Hazard damage is applied on arrival; hull is
  clamped at 0 and the ship becomes `lost`.
  Output: `VISIT <id> <CODE> cost=<c> fuel=<f> hull=<h> status=<ok|lost>`
- `SCAN <shipId>` — sample the body at the current position. One scan per body
  per ship. Sun has no data. Gain equals the body science value.
  Output: `SCAN <id> <CODE> gain=<g> science=<s> scans=<n>`
- `REPAIR <shipId> <units>` — units 1..50, 3 fuel per hull point, hull cap 100.
  Repairs are clipped by remaining hull space and by affordable fuel.
  Output: `REPAIR <id> units=<r> hull=<h> fuel=<f>`
- `UNDO <n>` — restore up to n snapshots (n 1..200, history depth cap 200).
  Output: `UNDO <applied> depth=<remaining>`
- `REPORT <shipId>` — two lines:
  `REPORT <id> pos=<CODE> fuel=<f> hull=<h> science=<s> scans=<n> status=<ok|lost>`
  `SCORE <id> <science*10 + scans*7 + fuel*2 + hull*3>`
- `CATALOG <shipId> [filter]` — filter is one of `all|scanned|unscanned|hazard|reachable`.
  Header `CATALOG <id> <filter> count=<n>`, then one line per body in
  `(dist asc, code asc)` order:
  `BODY <code> kind=<star|planet|moon> dist=<d> sci=<s> parent=<CODE|-> visited=<0|1> scanned=<0|1> cost=<t>`
- `RANK <k>` — k 1..20; ships ordered by score desc then id asc.
  Lines `RANK <i> <id> <score>` then `RANKED <n> total=<m>`.
- `STATS` — `STATS ships=<n> scans=<t> science=<sum> mean=<floor> median=<int> best=<id|-> lost=<n> visited=<sum>`

## Error precedence

Token count / unknown command -> `ERR SYNTAX`; malformed scalar or id ->
`ERR ARG`; then `ERR NO_SHIP`; then `ERR LOST`; then `ERR NO_BODY` / `ERR SAME`;
then `ERR FUEL` / `ERR DUP_SCAN` / `ERR NO_DATA` / `ERR NO_RESOURCE`;
`UNDO` on empty history -> `ERR NO_HISTORY`.

## Determinism

No clocks, no randomness, no file or network I/O. Snapshot history is a full
deep copy of the fleet taken before every successful mutation.
