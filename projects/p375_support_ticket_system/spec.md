# Support Ticket System (p375)

Headless stdin -> stdout line protocol. Every command is one line of whitespace
separated tokens. Blank lines are ignored, `QUIT` and EOF exit with status 0.
Invalid input always emits a single `ERR <CODE>` line and keeps the process
alive.

## Ticket model

- `id`: 1..24 chars, ASCII alphanumeric plus `_` and `-`, unique.
- `priority`: integer 1..5, where 5 is the most urgent.
- `minutes`: integer 0..1000000, the queued age of the ticket.
- `agent`: 1..16 chars, ASCII alphanumeric plus `_` and `-`.
- `state`: one of `OPEN`, `PENDING`, `RESOLVED`, `CLOSED`.
- `escalated`: counter of successful ESCALATE calls.
- `subject`: optional free text, words joined with `_`, truncated to 40 chars,
  default `-`.

## Deterministic urgency score

```
score = priority * 1000 + minutes / 20 + escalated * 250 + state_bonus
state_bonus: OPEN 400, PENDING 250, RESOLVED 100, CLOSED 0
```

`minutes / 20` is floor division (minutes is non-negative), so all arithmetic is
exact integer arithmetic. Ordering is score descending, then id ascending
(byte-lexicographic).

## Commands

| Command | Format | Success output |
| --- | --- | --- |
| CREATE | `CREATE <id> <priority> <minutes> <agent> [subject...]` | `OK CREATE <id> <score>` |
| UPDATE | `UPDATE <id> <priority> <minutes> <state>` | `OK UPDATE <id> <score>` |
| ASSIGN | `ASSIGN <id> <agent>` | `OK ASSIGN <id> <agent>` |
| ESCALATE | `ESCALATE <id>` | `OK ESCALATE <id> <priority> <score>` |
| PURGE | `PURGE <state>` | `OK PURGE <state> <count>` |
| UNDO | `UNDO` | `OK UNDO <restored-count>` |
| QUERY | `QUERY <state|ALL> [agent]` | `OK QUERY <count>` + detail lines |
| TOP | `TOP <k>` | `OK TOP <count>` + rank lines |
| STATS | `STATS` | `OK STATS <total>` + report lines |

Detail line: `T <id> <priority> <state> <agent> <minutes> <escalated> <score> <subject>`

Rank line: `R <rank> <id> <score>`

STATS lines, in fixed order:
`STATUS <state> <count>` for OPEN, PENDING, RESOLVED, CLOSED;
`PRIORITY <p> <count>` for 1..5;
`MEAN_MINUTES <floor mean>`; `MEDIAN_MINUTES <upper median>`;
`MAX_SCORE <id|-> <score>`; `UNRESOLVED <open+pending>`; `ESCALATED <sum>`.

## Rules, limits and errors

- Capacity 200 tickets; history ring buffer keeps the newest 64 snapshots.
- `ESCALATE` raises priority by one (capped at 5), increments `escalated`, and
  rejects CLOSED tickets with `ERR STATE`.
- `PURGE` removes every ticket in the requested state as one undoable batch,
  including an empty batch.
- `UNDO` replays the snapshot captured before the most recent successful
  CREATE, UPDATE, ASSIGN, ESCALATE or PURGE.
- k must be 1..100.

Codes: `ERR SYNTAX`, `ERR ID`, `ERR DUP_ID`, `ERR PRIORITY`, `ERR MINUTES`,
`ERR AGENT`, `ERR STATE`, `ERR NOT_FOUND`, `ERR CAPACITY`, `ERR K`,
`ERR UNDO_EMPTY`. Validation order per command: syntax/arity, then id syntax,
then scalar ranges, then lookup, then state rules.
