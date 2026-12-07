# Secure Password Vault (Model B)

## Protocol
One command per line on stdin, one or more result lines on stdout. Blank lines are ignored.
`EOF`, `EXIT`, and `QUIT` terminate with status 0. A malformed command prints `ERR <CODE>` and
processing continues. Every invalid input exits 0.

## Fields and bounds
- `id`: 1..32 chars from `A-Z a-z 0-9 _ -`; unique.
- `vault`: 1..24 chars from `A-Z a-z 0-9 _ -`.
- `service`: 1..48 printable ASCII chars, no whitespace and no `=`.
- `secret`: 1..64 printable ASCII chars, no whitespace; `=` is allowed after the first separator.
- `min_strength`: 0..10000. `limit`: 1..100. `steps`: 1..1000. `top`: 0..20.

## Strength (integer only, score 0..10000)
`length_points = min(len, 32) * 120`
`class_points = number_of_classes * 420`, classes are lower, upper, digit, symbol.
`unique_points = min(unique_chars, 24) * 80`
`repeat_penalty = min((len - unique_chars) * 35, 1200)`
`short_penalty = (8 - len) * 150` when len < 8, otherwise 0.
`common_penalty = 2000` when the lowercase secret is one of `password`, `123456`, `qwerty`,
`admin`, `letmein`, `welcome`, `secret`, `abc123`; otherwise 0.
`all_class_bonus = 500` when all four classes occur and len >= 12, otherwise 0.
`score = clamp(length_points + class_points + unique_points + all_class_bonus
               - repeat_penalty - short_penalty - common_penalty, 0, 10000)`.
Grades: `STRONG >= 7500`, `GOOD >= 5500`, `FAIR >= 3500`, `WEAK >= 1500`, else `CRITICAL`.

## Commands
- `REGISTER id= vault= service= secret=` -> `OK REGISTERED id= strength= grade= version=1`
- `UPDATE id= secret= [service=]` -> `OK UPDATED id= strength= grade= version=<new>`
- `REMOVE id=` -> `OK REMOVED id=`
- `ANALYZE id=` -> `OK ANALYZE id= length= classes= unique= repeats= common= strength= grade= version=`
- `FILTER [vault=] [min_strength=] [grade=] [sort=id|strength|service] [limit=]`
  one `ENTRY id= vault= service= strength= grade= version=` per match, then `COUNT <n>`.
  `strength` sorting is descending with id ascending tie-break; `service` is ascending with id tie-break.
- `ROLLBACK steps=` -> `OK ROLLBACK reverted=<applied> revision=<new revision>`
- `REPORT [top=]` -> `REPORT total= vaults= mean= median= p90= strong= good= fair= weak= critical=`
  followed by `TOP id= strength= grade=` rows (none gives `TOP NONE`).
- `EXIT` / `QUIT` / EOF -> clean exit.

## Errors
`ERR SYNTAX` (unknown command, bad token shape, duplicate key), `ERR ARG` (missing, unknown,
range-invalid or malformed value), `ERR EXISTS`, `ERR NOT_FOUND`, `ERR EMPTY` (rollback with no history).
No command crashes; errors always leave exit status 0.

## State and undo
Every successful state-changing command increments `revision`; rollback also increments it.
Each register/update/remove pushes one undo record. `ROLLBACK` reverses up to `steps` latest records,
restoring prior entry state and permanently dropping those undo records. Version numbers are per entry
and advance on update; rollback restores the saved version exactly.
