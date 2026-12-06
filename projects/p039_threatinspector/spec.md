# ThreatInspector — Line Protocol Specification

A headless malware triage engine over a single artifact registry. Every command
reads whitespace-separated tokens from one stdin line and writes zero or more
stdout lines. Blank lines are ignored. `QUIT` and `EOF` terminate with exit 0.

## Data model

An artifact record holds `id` (1..24 chars of `[A-Za-z0-9_.:-]`), `name`
(printable, 1..40 chars, no whitespace), `score` (integer 0..100 from the
classifier), `size` (integer KB 0..1,000,000), `class`, and `flags`
(bitmask 0..15: 1 packed, 2 network, 4 persistence, 8 obfuscated). At most
1000 records may live at once. Records start unquarantined.

Classes and their weights: `clean` 10, `pup` 30, `suspicious` 45,
`malware` 80, `ransomware` 95.

### Threat score (integer only, capped at 100)

```
base  = score * weight // 100
bonus = 3 * popcount(flags) + min(10, size // 256)
threat = min(100, base + bonus)
```

Verdict bands: `>=85 critical`, `>=65 high`, `>=40 medium`, `>=15 low`,
otherwise `benign`. Recommendation bands: `quarantine`, `isolate`, `review`,
`monitor`, `allow` respectively.

## Commands

| Command | Output |
|---|---|
| `ADD <id> <name> <score> <size> <class> <flags>` | `OK ADD <id> <threat>` |
| `UPDATE <id> <score> <class> <flags>` | `OK UPDATE <id> <threat>` |
| `REMOVE <id>` | `OK REMOVE <id>` |
| `QUARANTINE <id>` | `OK QUARANTINE <id> <threat>` |
| `UNDO` | `OK UNDO <KIND> <id>` |
| `SCAN <id>` | `SCAN <id> <threat> <verdict> <action>` |
| `TOP <k>` | `RANK <pos> <id> <threat> <verdict>` per row |
| `LIST <class\|ALL> <minScore>` | `ITEM <id> <name> <score> <class> <flags> <threat>` per row |
| `STATS` | two lines: counts/mean/median and per-class counts |

`TOP` orders by threat descending, then score descending, then id ascending.
`LIST` orders by id ascending. Empty result sets print `EMPTY`. `STATS` uses
floor mean and lower-median for even counts (`(a[n/2-1]+a[n/2])//2`).

## Mutations and undo

`QUARANTINE` fails unless the current verdict is `high` or `critical`.
Each successful `ADD`/`UPDATE`/`REMOVE`/`QUARANTINE` pushes an inverse entry
onto a 250-deep journal; `UNDO` pops it and reports which record changed.

## Errors

All diagnostics go to stdout as `ERR <CODE>` with process exit code 0.
Codes: `ARG_COUNT`, `UNKNOWN_CMD`, `BAD_ID`, `BAD_NAME`, `BAD_INT`,
`BAD_CLASS`, `DUP_ID`, `NOT_FOUND`, `CAPACITY`, `ALREADY_QUAR`,
`LOW_THREAT`, `EMPTY_HISTORY`.
