# Secret Note Keeper — Line Protocol Spec

Engine reads stdin tokens line by line (blank lines ignored, `QUIT`/EOF exits 0) and
writes deterministic stdout. All arithmetic is exact integer arithmetic.

## Commands

| Command | Syntax | Success output |
|---|---|---|
| BOOK | `BOOK <bid> <name>` | `OK BOOK <bid> <book_total>` |
| ADD | `ADD <nid> <bid> <prio> <plain>` | `OK ADD <nid> <bid> <score>` |
| EDIT | `EDIT <nid> <prio> <plain>` | `OK EDIT <nid> <rev> <score>` |
| DEL | `DEL <nid>` | `OK DEL <nid> <active_total>` |
| FIND | `FIND <bid\|*> <token\|->` | `RESULT <count>` + `N ...` lines |
| RANK | `RANK <k>` | `RANKED <k> <count>` + `N ...` lines |
| STATS | `STATS` | one `STATS ...` row |
| UNDO | `UNDO` | `OK UNDO <kind> <nid\|bid>` |

`N` row: `N <nid> <bid> <prio> <rev> <len> <score> <plain>`.

## Validation & errors (printed, exit stays 0)

* ids: 1..12 chars of `[A-Za-z0-9_]`; plain/token: 1..64 printable ASCII (33..126);
  prio 1..5; rank `k` 1..100.
* `ERR ARG`, `ERR DUP_BOOK`, `ERR NO_BOOK`, `ERR DUP_NOTE`, `ERR NO_NOTE`,
  `ERR RANGE`, `ERR CMD`, `ERR NOTHING_TO_UNDO`.

## Cipher

Stored body is a reversible rotator over printable ASCII 32..126:
`key = (sum(ord(c) for c in bid) * 3 + sum(ord(c) for c in nid) * 5) % 95`,
`out[i] = (plain[i] - 32 + (key + i*7) % 95) % 95 + 32`. Decoding subtracts the same shift.

## Score / ordering

`score = prio*1000 + len*2 + rev*11 + book_seq*5` where `book_seq` is the 1-based
creation ordinal of the notebook. Ordering is score desc, then id ascending (ASCII).

## STATS row

`STATS <books> <active> <deleted> <sum_prio> <mean_prio> <median_prio> <max_len> <bytes> <top_book> <top_count>`
with `-` for undefined mean/median/top_book. Mean is floor(sum/active); median is the
lower median of active priorities; bytes = sum of stored ciphertext lengths.

## Undo

A stack of inverse records for BOOK/ADD/EDIT/DEL. Undo of BOOK removes the notebook and
all of its notes (including deleted tombstones). Undo stack survives only in memory.
