# SportGame Match Analysis

A deterministic stdin/stdout engine for recording player match performances,
ranking them, filtering reports, and rolling back the latest change. Blank
lines are ignored. `QUIT` or end of input exits with status 0.

## Commands

| Command | Syntax | Success output |
|---|---|---|
| ADD | `ADD <id> <sport> <player> <goals> <assists> <minutes> <rating>` | `OK ADD <id>` |
| UPDATE | `UPDATE <id> <goals> <assists> <minutes> <rating>` | `OK UPDATE <id>` |
| DELETE | `DELETE <id>` | `OK DELETE <id>` |
| UNDO | `UNDO` | `OK UNDO <action> <id>` |
| LIST | `LIST [sport [min_rating]]` | `LIST <n>` then records |
| TOP | `TOP <k> [sport]` | `TOP <n>` then ranks |
| STATS | `STATS [sport]` | one aggregate line |

Tokens are whitespace-separated and command words are case-insensitive.
Identifiers and player names are 1..24/32 characters using ASCII letters,
digits, `_` and `-`. Sports are 1..16 lowercase letters.

`goals` and `assists` are integers in 0..99, `minutes` is 0..240, and
`rating` is 0..100. The four metric fields are all required for ADD and
UPDATE. Every field is stored as an exact integer.

## Score and ordering

The performance score is exact integer arithmetic:

`score = goals * 300 + assists * 180 + rating * 4 + (minutes >= 90 ? 50 : minutes / 2)`

`LIST` sorts matches by ascending id. `TOP` sorts by descending score and
then ascending id. Ranks are 1-based, and `k` is 1..1000; when fewer matches
exist, all available matches are ranked.

`STATS` computes sums, integer mean rating (`rating_sum // count`), and the
best match by the same score/id tie-break. With no matching matches it prints
zero totals and `-` as the best id.

## Output records

`LIST` lines after its header:
`MATCH <id> <sport> <player> <goals> <assists> <minutes> <rating> <score>`

`TOP` lines after its header:
`RANK <position> <id> <score>`

`STATS` line:
`STATS <count> <goal_sum> <assist_sum> <minute_sum> <avg_rating> <best_id> <best_score>`

## Validation and errors

Errors are printed as `ERR <CODE>` and never terminate the process.
Codes are `SYNTAX` (wrong argument count), `ARG` (bad token/number),
`RANGE` (numeric value outside its domain), `UNKNOWN` (unknown command),
`EXISTS` (duplicate ADD id), `NOT_FOUND` (unknown UPDATE/DELETE id), and
`NO_HISTORY` (UNDO with an empty log). A later valid command continues
normally, including after every error. `UNDO` reverses only the most recent
successful ADD, UPDATE, or DELETE; failed commands are not logged.
