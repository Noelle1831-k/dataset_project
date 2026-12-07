# SafeScan — line protocol specification (v1)

SafeScan is a headless security scanner. Artifacts (files, applications, system
files) are registered, scanned for threats, verified against a recorded hash,
ranked, filtered, aggregated and rolled back. Every response is a single line of
ASCII text. Input arrives on stdin, one command per line; blank lines are
ignored; `QUIT` or end-of-input terminates with exit code 0.

## Grammar

`<CMD> <arg> ...` — commands and `kind` keywords are case-insensitive, hashes
are lower-cased before storage and comparison. Integers are signed decimal
literals parsed strictly (no `0x`, no decimals, no underscores).

## Commands

| Command | Meaning | Success output |
| --- | --- | --- |
| `ADD id kind size hash severity` | register artifact | `OK ADD <id>` |
| `SCAN id` | compute threat score | `SCAN <id> SCORE <s> FINDINGS <n> ALERT\|CLEAR` |
| `INTEGRITY id hash` | verify recorded hash | `INTEGRITY <id> MATCH` / `INTEGRITY <id> MISMATCH ALERT` |
| `SET threshold` | set global alert threshold | `OK SET <t>` |
| `DEL id` | remove artifact | `OK DEL <id>` |
| `UNDO` | roll back the newest mutation | `OK UNDO <ACTION>` |
| `SHOW id` | one artifact report | `SHOW <id> KIND=<k> SIZE=<n> HASH=<h> SCORE=<s> STATUS=<NEW\|SCANNED> TAMPERED=<0\|1> ALERTS=<n>` |
| `LIST scope minScore` | filter by kind (`ALL`/`FILE`/`APP`/`SYS`) and minimum score | `LIST <count>` then `ITEM <id> <kind> <score> <status>` |
| `RANK k` | top-k deterministic ranking | `RANK <returned>` then `R <pos> <id> <score>` |
| `STATS` | aggregate report | `STATS count=<n> scanned=<n> alerts=<n> tampered=<n> threshold=<t> avg=<a> median=<m> max=<x> undo=<u>` |
| `HIST` | undo depth | `HIST <depth>` |

## Domain rules

* `id` must satisfy `1 <= id <= 9999`; `kind` in {`FILE`,`APP`,`SYS`};
  `size` is a non-negative byte count; `hash` is 4..16 lower-case hex digits;
  `severity` is `0..100`; `threshold` is `0..100` (default `60`); `k > 0`.
* Threat score (exact integer arithmetic, clamped to `0..100`):
  `severity + kindBonus + min(30, size/1024) + entropy + probe*2` where
  `kindBonus` is FILE 0, APP 5, SYS 10; `acc` is the rolling
  `acc = (acc*31 + ord(c)) mod 10000` over the hash; `entropy = acc mod 21`;
  `probe = acc mod 7`.
* Findings: `score/20 + (1 if size/1024 >= 8) + (1 if tampered)`.
* An alert is raised when `score >= threshold` or the artifact is tampered.
  Alert counters are cumulative and are restored by `UNDO`.
* `LIST` filters by scope (`ALL` accepts every kind) and `score >= minScore`.
* `RANK` orders by score descending, then id ascending; `k` is clamped to the
  artifact count. `RANK 0` is an argument error.
* `STATS`: `avg` is floor(total/count) (0 when empty), `median` is the middle
  element for odd counts and floor mean of the two middle values for even ones,
  `max` is 0 when empty. Scores of unscanned artifacts are 0.
* `UNDO` restores the exact pre-mutation artifact (or threshold) plus alert and
  threshold counters; history holds at most 200 entries (oldest dropped).

## Errors (always on stdout, exit code 0)

`ERR SYNTAX` wrong arity / non-numeric token, `ERR ARG` malformed identifier or
hash, `ERR KIND` unknown kind, `ERR RANGE` value outside its domain,
`ERR DUP_ID` duplicate registration, `ERR NOT_FOUND` unknown id, `ERR EMPTY`
nothing to undo.
