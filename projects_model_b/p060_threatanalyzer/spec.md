# ThreatAnalyzer line protocol

All values are exact integers; no clocks or randomness are used. Blank lines are ignored.
A successful mutation prints `OK ...`; a rejection prints `ERR <CODE>` and processing continues.
Codes: SYNTAX, ARG, VALUE, EXISTS, NOT_FOUND, LOCKED, EMPTY, RANGE.

Entities have a `T` + 1..6 digit id, severity 1..10, confidence 0..100,
source in net|log|user|host, category in malware|phish|intrusion|anomaly|exfil,
status in open|triage|closed. Risk is `severity*100+confidence`; an alert is risk >= 900.

- `REGISTER id=T1 severity=7 confidence=80 source=net category=malware [status=open]`
- `UPDATE id=T1 severity=9 [confidence=..] [status=..] [source=..] [category=..]`
- `REMOVE id=T1`
- `ROLLBACK steps=N` undoes the last N state changes (closed threats are unlocked by undo).
- `FILTER severity>=7 status=open sort=risk order=desc limit=3`
  Numeric keys severity/confidence accept >=,<=,>,<,=; text keys accept =.
  Sort keys: id|risk|severity|confidence. Ties use id ascending.
- `LEADERBOARD metric=risk top=3` prints `RANK pos=.. id=.. score=..` and `TOTAL n`.
- `REPORT` prints totals, status counts, alert count, mean/median/p90/max risk and journal depth.
- `EXIT` or `QUIT` ends with status 0; EOF also ends cleanly.

`FILTER` prints one `THREAT ...` line per returned row followed by `COUNT n` (post-limit).
`REPORT` uses floor mean, lower median, and nearest-rank p90 (`index=(9*n-1)//10`).
