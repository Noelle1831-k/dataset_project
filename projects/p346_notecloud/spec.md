# NoteCloud - line protocol specification

Every command occupies one input line; tokens are separated by single or repeated
spaces. Blank lines are ignored. `QUIT` or end of input terminates with exit code 0.
Invalid input always prints one `ERR <CODE>` line on stdout and keeps the session alive.

## Tokens

- Identifiers (`nb_id`, `note_id`, `title`, `name`, tags): 1..23 characters, only
  alphanumerics, `_` and `-`. Titles and notebook names use the same grammar but may
  be up to 31 characters.
- Integers: optional `+`/`-` sign followed by digits, then range checked. No overflow
  text is accepted. Negative values are out of every documented range.
- Tag lists: either `-` (no tags) or up to 4 comma separated tags (`t1,t2`), no
  duplicates.

## State

A notebook has a unique id, a name and a positive capacity (1..200). A note lives in
exactly one notebook and has a unique id, title, body length (0..100000), integer
score (0..1000), up to four tags, and a synced flag. Every successful state change
increments the revision counter `rev`.

## Commands

| Command | Form | Success output |
| --- | --- | --- |
| NB | `NB <nb_id> <name> <capacity>` | `OK NB <nb_id> <capacity>` |
| NOTE | `NOTE <nb_id> <note_id> <title> <body_len> <score> <tags>` | `OK NOTE <note_id> <nb_id> <note_count>` |
| EDIT | `EDIT <note_id> <body_len> <score> <tags>` | `OK EDIT <note_id> <body_len> <score> <tag_count>` |
| DEL | `DEL <note_id>` | `OK DEL <note_id> <remaining_in_notebook>` |
| UNDO | `UNDO <k>` | `OK UNDO <k> <rev>` |
| LIST | `LIST <nb_id> <min_score>` | `LIST <count>` then `<note_id> <score> <body_len> <title> <tag_count>` lines |
| TOP | `TOP <k>` | `TOP <count>` then `<note_id> <score> <title> <nb_id>` lines |
| STATS | `STATS` | `STATS nb=<n> notes=<n> bytes=<n> mean=<n> median=<n> tags=<n> top=<tag> topn=<n> rev=<r>` |
| SYNC | `SYNC` | `SYNC rev=<r> dirty=<d> bytes=<b> notes=<n>` |

`LIST` keeps notes whose score is >= `min_score`, ordered by score descending, then
title ascending, then id ascending. `TOP` ranks all live notes globally by score
descending, then title ascending, then id ascending. Ranking is deterministic.

`STATS` uses exact integer arithmetic: `mean` is `sum // notes` (0 when empty),
`median` is the lower median (0 when empty), `tags` is the total number of tag
entries, and `top` is the most frequent tag with lexicographic smallest tag on a tie
(`-` plus `topn=0` when no tags exist).

`SYNC` marks every live note synced and reports how many notes were dirty
(unsynced before the call), the total body bytes of live notes and the live note
count.

## Errors

| Code | Meaning |
| --- | --- |
| `ERR SYNTAX` | unknown command, wrong token count, or trailing tokens |
| `ERR ARG` | malformed identifier, integer out of range, bad tag list, bad count |
| `ERR DUP` | notebook or note id already exists (deleted ids stay reserved) |
| `ERR NOENT` | notebook or note id does not exist |
| `ERR CAP` | notebook note capacity reached, or global notebook/history limits |
| `ERR UNDO` | undo count is larger than the recorded history depth |

`UNDO k` reverts the last `k` note mutations (NOTE, EDIT, DEL) in LIFO order, so a
create is removed, an edit is restored to its previous body/score/tags/sync flag,
and a delete is re-inserted with its notebook binding. `UNDO` fails atomically when
`k` exceeds the history depth.

Limits: 50 notebooks, 1024 notes, history depth 1024.

## Example

```
NB work Work 3
NOTE work n1 alpha 120 80 dev,api
EDIT n1 140 95 dev,api,db
LIST work 90
TOP 2
STATS
UNDO 1
STATS
QUIT
```
