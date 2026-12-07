# NoteHub Model-B CLI Specification

## Transport
The engine reads UTF-8 lines from stdin and writes canonical ASCII lines to stdout.
Blank lines are ignored. `EOF`, `EXIT`, and `QUIT` terminate with status 0.
Every malformed request produces one `ERR <CODE>` line and processing continues.
Error codes are `SYNTAX`, `ARG`, `UNKNOWN`, `RANGE`, `NOT_FOUND`, `STATE`, and `EMPTY`.

## Tokens
Requests are a command word followed by whitespace-separated `key=value` tokens.
Values are unquoted tokens of 1..32 characters from `A-Z a-z 0-9 _ . : -`.
Integers use optional minus followed by decimal digits; a leading plus is rejected.
The accepted portable range is -9007199254740991..9007199254740991.
At most twelve fields are accepted and duplicate keys are errors.

## Model
A note has integer `id` (positive, monotonic within the current history), `title`,
`lang` in `c cpp py js go rs sh`, `topic`, integer `score` in 0..100,
`status` in `draft active archived`, `tag`, and integer `rev`.
New notes default to `status=draft`, `tag=general`, and `rev=1`.

Status transitions are strict: draft may become active or archived; active may
become archived; archived may become draft. Repeating the current status is
allowed. All other transitions yield `ERR STATE`.

## Commands
`REGISTER title=<t> lang=<l> topic=<t> score=<n> [status=<s>] [tag=<t>]`
creates a note and prints `OK id=<id>`.

`UPDATE id=<id> [title=] [lang=] [topic=] [score=] [status=] [tag=]`
requires an existing id and at least one mutable field; it prints
`OK id=<id> rev=<rev>` after incrementing the revision.

`REMOVE id=<id>` records a snapshot, removes the note, and prints
`OK removed=<id>`.

`ROLLBACK [steps=<n>]` defaults to one step, accepts 1..64, and restores the
oldest of the requested pre-mutation snapshots. It prints
`OK rolled=<n> history=<remaining-frames>`. Requesting more frames than exist is
`ERR RANGE`; empty history is `ERR EMPTY`.

`FILTER [lang=] [status=] [topic=] [tag=] [min_score=] [max_score=]
[sort=id|title|score|rev] [order=asc|desc] [limit=1..100]`
prints `RESULT count=<shown> total=<matched>`, followed by one canonical
`NOTE id=... title=... lang=... topic=... score=... status=... tag=... rev=...`
line per note. Score bounds are inclusive. Ties are broken by ascending id.
The default sort is `score desc`; default limit is 100.

`LEADERBOARD [n=1..20] [lang=] [topic=] [status=]` ranks by descending score,
then ascending id, and prints `RANK pos=<p> id=<id> score=<s> title=<t>
lang=<l>` lines followed by `TOTAL n=<matched>`. The default n is 5 and output is
truncated to n.

`REPORT [group=lang|topic|status]` (default `lang`) groups all notes by the
selected key and prints groups in ascending key order:
`GROUP key=<k> count=<n> mean=<m> median=<m> min=<m> max=<m> p90=<p>
active=<a> archived=<x> outliers=<o>`.
Mean is integer floor division. Median is the lower median for even counts.
The 90th percentile uses nearest-rank index `floor((9*n+9)/10)-1`. Outliers are
scores outside the inclusive band 25..75. An empty registry prints
`RESULT groups=0`.

## Determinism
No clocks, randomness, network, external data, or floating-point arithmetic are
used. Sorting is stable through explicit id tie-breaks. Values are emitted with
plain base-10 integer formatting.
