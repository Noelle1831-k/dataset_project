# Office Document Generator — CLI Specification

A deterministic, stateful document assembly engine. Input is a line protocol on
stdin; output goes to stdout. Blank lines are ignored, `QUIT` terminates, and
end-of-file terminates. Every response is one line. Invalid input never aborts
the process: an `ERR <CODE>` line is printed and the exit code stays `0`.

## Entities

A **document** has an id, a type (`LETTER`, `MEMO`, `REPORT`, `SLIDES`), a
single-token title, a layout style (`COMPACT`, `NORMAL`, `WIDE`, default
`NORMAL`), and an ordered list of **blocks**. A block has a section id, a kind
(`TEXT`, `TABLE`, `IMAGE`), a positive integer size, and a heading token.

Limits: at most 64 documents, at most 256 blocks per document, ids are 1–16
characters of `[A-Za-z0-9_-]`, titles/headings are 1–24 printable characters
without whitespace, block sizes are `1..9999`.

## Layout weights

`cost(TEXT,n) = 2*n`, `cost(TABLE,n) = 4*n+6`, `cost(IMAGE,n) = 5*n`.
Page capacity by style: `COMPACT` 150, `NORMAL` 120, `WIDE` 96.

## Commands

| Command | Response on success |
|---|---|
| `DOC <docId> <type> <title>` | `OK DOC <docId>` |
| `ADD <docId> <secId> <kind> <units> <heading>` | `OK ADD <docId> <secId>` |
| `EDIT <docId> <secId> <units>` | `OK EDIT <docId> <secId> <units>` |
| `DEL <docId> <secId>` | `OK DEL <docId> <secId>` |
| `LAYOUT <docId> <style>` | `OK LAYOUT <docId> <style>` |
| `PAGE <docId>` | `PAGE <docId> pages=<p> used=<u> fill=<f1,...>` |
| `RANK <type> <k>` | `RANK <count>` then `<docId> <score>` per line |
| `STATS` | `STATS docs=.. blocks=.. units=.. mean=.. median=.. outliers=..` |
| `UNDO` | `UNDO <label>` where label is the undone command verb |
| `QUIT` / EOF | terminate, exit 0 |

`ADD` appends the block at the end of the document. `EDIT` sets the absolute
size of an existing block. `DEL` removes a block. Blocks keep insertion order.

## Pagination (`PAGE`)

Blocks are placed sequentially into pages of the document's capacity. `TEXT`
blocks may split across a page boundary; `TABLE` and `IMAGE` blocks never
split at a boundary if they do not fit — a fresh page is started first, though a
single oversized block still fills whole pages. The response reports the page
count, the total cost, and the used units of each page (dash `-` when there are
no pages). Trailing partially filled pages are reported.

## Ranking (`RANK`)

`score = 10*cost + 7*blockCount + typeBonus + 2*titleLength` with bonuses
`LETTER=5, MEMO=10, REPORT=15, SLIDES=20`. Only documents of the requested type
participate. Sort by score descending, then doc id ascending. `k` is clamped to
the number of matching documents (say `RANK 3` with 2 documents returns 2).

## Statistics (`STATS`)

Totals over every document and block: `units` is the sum of block costs;
`mean` is `units / documents` using floor division (0 when no documents);
`median` is the lower median of the sorted list of per-block costs, i.e.
`sorted[(n-1)//2]` (0 when no blocks); `outliers` counts blocks whose cost is
strictly greater than `2 * (units / blocks)`, both divisions flooring.

## Undo (`UNDO`)

Every successful mutating command (`DOC`, `ADD`, `EDIT`, `DEL`, `LAYOUT`)
pushes one snapshot. `UNDO` restores the most recent snapshot and echoes the
label of the undone command. Undo with an empty stack is `ERR STATE`.

## Error codes

`SYNTAX` wrong token count, `ID` malformed identifier, `TYPE` unknown
document type or style, `ARG` malformed title/heading or out-of-range size,
`DUP` duplicate document or section id, `NOENT` unknown document or section,
`LIMIT` capacity exceeded, `STATE` undo on an empty history. Unknown verbs
report `ERR SYNTAX`. Validation order is: token count, field syntax, entity
existence, duplicate, capacity.

## Worked example

```
DOC d1 REPORT Notes
OK DOC d1
ADD d1 s1 TEXT 20 Intro
OK ADD d1 s1
ADD d1 s2 TABLE 8 Grid
OK ADD d1 s2
PAGE d1
PAGE d1 pages=1 used=78 fill=78
RANK REPORT 1
RANK 1
d1 819
UNDO
UNDO ADD
```
