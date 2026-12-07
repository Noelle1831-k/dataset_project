# SecureDetect line protocol

One command per stdin line. Blank lines and `#` comment lines are ignored. EOF or `QUIT` exits 0.
Any invalid input prints one `ERR <CODE>` line and leaves state untouched.

## Commands
- `ADD <id> <type> <severity> <src> <score>` -> `OK ADD <id>`
  type in MALWARE|INTRUSION|PHISHING|DDOS|EXFIL, severity 1..5, score 0..1000
- `UPDATE <id> <severity> <score>` -> `OK UPDATE <id>`
- `MITIGATE <id>` -> `OK MITIGATE <id>` (ACTIVE becomes MITIGATED)
- `DEL <id>` -> `OK DEL <id>`
- `UNDO` -> `OK UNDO <action> <id>`, or `ERR UNDO_EMPTY`
- `SHOW <id>` -> `ALERT <id> <type> <severity> <src> <score> <status>`
- `QUERY <minSev> <maxSev> <type|ALL>` -> `QUERY <n>` then `ALERT ...` rows,
  ordered by score descending then id ascending
- `TOP <k>` -> `TOP <n>` then `RANK <rank> <id> <score>` for ACTIVE alerts
- `STATS` -> `STATS total=... active=... mitigated=... avg_sev=... avg_score=... max_score=... types=T:C,...`
- `LOG` -> `LOG <n>` then `EVT <seq> <action> <id>`

## Errors
`ERR SYNTAX`, `ERR ARG`, `ERR ID`, `ERR TYPE`, `ERR RANGE`, `ERR EXISTS`,
`ERR MISSING`, `ERR CAPACITY`, `ERR ALREADY`, `ERR UNDO_EMPTY`.
Averages use floor division on non-negative totals; capacity is 500 alerts.
