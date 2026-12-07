# Error Logger — Line Protocol Specification

One command per stdin line. Blank lines are ignored. `QUIT` or EOF exits with 0.
Every failure prints a single `ERR <CODE>` line and continues (exit code stays 0).

## Records
A record holds: integer id (1..2147483647), project slug, module slug, severity,
integer timestamp, message, status (`open`/`resolved`), and an ordered tag list.
Slugs: 1..32 chars of `[a-z0-9_-]`. Message: 1..200 printable chars (the remaining
words of the line, joined by single spaces). Max 1000 live records, max 8 tags each.
Severity weights: `low`=10, `med`=25, `high`=50, `crit`=100.

## Commands
| Command | Reply |
| --- | --- |
| `ADD <id> <proj> <mod> <sev> <ts> <msg...>` | `OK <id>` |
| `UPDATE <id> <sev> <ts> <msg...>` | `OK <id>` |
| `TAG <id> <tag>` / `UNTAG <id> <tag>` | `OK <id> <ntags>` |
| `RESOLVE <id>` / `REOPEN <id>` | `OK <id>` |
| `DEL <id>` | `OK <id>` |
| `GET <id>` | `ID <id> <proj> <mod> <sev> <ts> <status> <ntags> <tags|->` (then `  <msg>`) |
| `QUERY <proj|*> <sev|*> <open|resolved|*> <tag|*>` | `COUNT <n>` then `<id> <sev> <ts> <status>` ordered by id asc |
| `RANK <proj|*> <k>` | `RANK <n>` then `<pos> <id> <score>` |
| `STATS <proj|*>` | `STATS <total> <open> <resolved> <sumw> <meanw> <medianw> <maxw> <tagged>` then `TOP <id> <score>` and `P <proj> <count> <open>` lines |
| `HISTORY <n>` | `HIST <k>` then `<seq> <action> <id>` newest first |
| `UNDO` | `UNDO <action> <id>` |
| `DEPTH` | `DEPTH <n>` remaining undo slots |

## Scoring & ordering
`score = weight*100 + (open ? 50 : 0) + min(tags,5)*10`.
`RANK` sorts by score desc, then timestamp desc, then id asc, and returns the top k.
`meanw = sumw // total` and `medianw` is the lower-middle integer for even counts
(`(a+b)//2`), both computed only on non-negative values. `TOP` uses the same key.
An empty registry yields `STATS 0 0 0 0 0 0 0 0`, `TOP -1 0` and no `P` lines.

## Error codes
`ERR CMD` unknown verb, `ERR ARG` wrong arity, `ERR ID` bad id, `ERR SEV` bad severity,
`ERR TS` bad timestamp, `ERR PROJ` / `ERR MOD` bad slug, `ERR MSG` bad message,
`ERR TAG` bad tag, `ERR DUP` duplicate id, `ERR NOENT` unknown id/tag, `ERR CAP` tag or
record capacity, `ERR FULL` registry full, `ERR STATE` illegal status transition,
`ERR EMPTY` undo stack empty.

## Undo / history
Every successful mutation pushes an inverse action (capacity 64, oldest dropped) and
appends a history entry. `UNDO` replays exactly one inverse and is itself not undoable.
