# p371_text_snippet_organizer — Text Snippet Organizer

Line protocol engine on stdin/stdout. Blank lines are ignored, `QUIT` or EOF ends the
session with exit code 0. Every rejection prints `ERR <CODE>` on stdout and keeps the
process alive.

## Record

`id` (a-z, 0-9, `_`, `-`; 1..12 chars), `tag` (same alphabet, 1..10), `lang`
(lowercase letters, 2..6), `chars` (0..1000000), `score` (0..10000), `desc`
(printable ASCII, 1..200 chars, may contain single spaces).

Capacity: 64 snippets. Undo stack depth: 64 entries.

## Commands

| Command | Form | Success output |
| --- | --- | --- |
| ADD | `ADD id tag lang chars score desc...` | `OK ADD <id> <count>` |
| UPD | `UPD id chars score desc...` | `OK UPD <id> <score>` |
| RETAG | `RETAG id tag` | `OK RETAG <id> <tag>` |
| DEL | `DEL id` | `OK DEL <id> <count>` |
| UNDO | `UNDO` | `OK UNDO <OP> ...` (inverse of last mutation) |
| GET | `GET id` | `GET <id> <tag> <lang> <chars> <score> <desc>` |
| TOP | `TOP k tag\|*` | `TOPK <m>` then `R<i> <id> <score> <chars>` |
| SEARCH | `SEARCH text...` | `SEARCH <m>` then `S<i> <id> <score> <chars>` |
| STATS | `STATS tag\|*` | `STATS <n> <total> <mean> <median> <min> <max>` |
| WRAP | `WRAP id width` | `WRAP <lines>` then `L<i> <text>` |

Ranking order everywhere: `score` descending, then `chars` ascending, then `id`
ascending (byte-lexicographic). `TOP k` emits at most `k` rows; `k` is 0..100.

`STATS` uses floor division for the mean and `(c[n/2-1]+c[n/2])/2` for the even-case
median; the empty selection prints `STATS 0 0 0 0 0 0`.

`WRAP` re-flows `desc` greedily at word boundaries with the given width (1..200); a
single word longer than the width occupies its own line untouched.

## Errors

`ERR SYNTAX` (wrong arity), `ERR ARG` (bad id/tag/lang/number/range), `ERR DUP`
(existing id), `ERR FULL` (capacity), `ERR NOTFOUND`, `ERR NOHIST`, `ERR UNKNOWN`.
