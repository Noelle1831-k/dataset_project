# BookNote — line protocol specification

All input arrives on stdin, one command per line, tokens separated by runs of
whitespace. Blank lines are ignored. `QUIT` and EOF terminate with exit code 0.
Every command prints exactly one status line (or a block terminated by `END n`).
Errors print `ERR <CODE>` and never abort the process. All arithmetic is exact
integer arithmetic; averages are floor divisions of non-negative values.

## Identifiers and tokens
- id: characters `[A-Za-z0-9_-]`, length 1..16, unique per entity kind.
- plain token (title/author/category/tag): printable non-space characters,
  length 1..32.
- integers: decimal digits only (no sign, no `+`), up to 9 characters, range
  checked per command. Negative input is therefore `ERR BAD_NUM`.

## Note weight
`weight(kind)`: text=1, highlight=3, audio=5, image=2.
`score = words * weight(kind) + chapter * 10`.

## Commands
1. `BOOK <bid> <title> <author> <pages> <category>`
   pages in 1..20000. Success: `OK BOOK <bid> <pages>`.
   Errors: ARG_COUNT, BAD_ID, BAD_TOKEN, BAD_NUM, DUP_ID, CAP_FULL.
2. `NOTE <nid> <bid> <chapter> <kind> <words> <tag>`
   chapter 1..999, kind in {text,highlight,audio,image}, words 0..100000.
   Success: `OK NOTE <nid> <score>`. Errors: ARG_COUNT, BAD_ID, BAD_NUM,
   BAD_KIND, BAD_TOKEN, NO_BOOK, DUP_NOTE, CAP_FULL.
3. `REVISE <nid> <words> <tag>` — success `OK REVISE <nid> <score>`.
   Errors: ARG_COUNT, BAD_ID, BAD_NUM, BAD_TOKEN, NO_NOTE.
4. `DEL <nid>` — success `OK DEL <nid>` (the note is removable by UNDO).
   Errors: ARG_COUNT, BAD_ID, NO_NOTE.
5. `UNDO <k>` (1..1000) — reverts up to k most recent state transitions and
   prints `OK UNDO <k> <restored>`; restored is min(k, recorded actions).
   Errors: ARG_COUNT, BAD_NUM.
6. `LIST <bid>` — notes ordered by chapter asc, then nid asc (byte order):
   `NOTE <nid> <chapter> <kind> <words> <tag>` ... `END <count>`.
   Errors: ARG_COUNT, BAD_ID, NO_BOOK.
7. `SEARCH <bid> <tag-prefix>` — notes whose tag starts with the prefix,
   ordered by score desc then nid asc: `MATCH <nid> <score>`, `END <count>`.
   Errors: ARG_COUNT, BAD_ID, BAD_TOKEN, NO_BOOK.
8. `RANK <bid> <k>` (k 1..1000) — top-k by score desc then nid asc:
   `RANK <rank> <nid> <score>` with rank starting at 1, then `END <emitted>`.
   Errors: ARG_COUNT, BAD_ID, BAD_NUM, NO_BOOK.
9. `STATS <bid>` — `STATS <count> <total_words> <avg_words> <median_words>
   <max_chapter> <distinct_tags>`. avg = total_words // count (0 when empty),
   median = element at index (count-1)//2 of words sorted ascending.
   Errors: ARG_COUNT, BAD_ID, NO_BOOK.
10. `TOPS <k>` (k 1..1000) — books by total words desc then bid asc:
    `TOPS <rank> <bid> <total_words>`, then `END <emitted>`.
    Errors: ARG_COUNT, BAD_NUM.

Unknown command: `ERR UNKNOWN_CMD`.

## Capacities
512 books, 4096 notes, 8192 undo records (oldest records dropped first).
Exceeding a capacity yields `ERR CAP_FULL`.

## Undo semantics
Every mutation records one inverse action:
- BOOK insert -> remove the book and any notes attached to it.
- NOTE insert -> remove that note.
- REVISE -> restore previous words and tag (the score is recomputed).
- DEL -> re-insert the removed note at its original chapter.
Undo consumes records newest-first; purging a book also purges its notes from
the record list so later undos stay consistent.
