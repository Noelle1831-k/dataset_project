# Data Similarity Analyzer — CLI contract

Line protocol on stdin, one command per line, tokens separated by arbitrary
whitespace. Blank lines are ignored. Unknown commands answer `ERR UNKNOWN`.
`QUIT` or EOF terminates with exit code 0. Every error is printed on stdout
as `ERR <CODE>` and never changes state unless explicitly documented.

## Limits

- dataset id: 1..12 characters from `[A-Za-z0-9_]`, case sensitive.
- token: 1..16 characters from `[A-Za-z0-9_]`.
- at most 16 datasets, at most 64 tokens (multiset entries) per dataset.
- at most 20 tokens per `ADD` call; `ADD <ds>` alone creates an empty dataset.
- similarity scores are integer basis points `0..10000` (floor of ratio).
- undo history keeps the last 64 mutating operations.

## Commands

| command | behaviour | success output |
| --- | --- | --- |
| `ADD <ds> [t1 ...]` | create dataset if absent (zero tokens allowed), append tokens (multiset) | `OK <ds> <total>` |
| `DEL <ds>` | delete dataset and its tokens | `OK <ds> <removed>` |
| `GET <ds>` | dataset summary, `top` = most frequent token, ties lexicographically smallest, `-` when empty | `DATASET <ds> <total> <unique> <top>` |
| `LIST` | all datasets sorted by id ascending | `COUNT <n>` then `ITEM <ds> <total> <unique>` per dataset |
| `MERGE <dst> <src>` | append every source token to destination, source unchanged | `OK <dst> <total>` |
| `SIM <a> <b> <metric>` | metric in `jaccard`, `cosine`, `dice`; empty side scores 0 | `SIM <metric> <a> <b> <bps>` |
| `NEAR <ds> <k> <metric>` | other datasets ranked by score descending, ties by id ascending, at most `k` rows | `NEAR <n>` then `RANK <pos> <ds> <bps>` |
| `UNDO` | restore state before the last ADD/DEL/MERGE | `UNDO <ADD|DEL|MERGE>` |
| `STATS` | dataset count, token total, global unique tokens, integer mean, upper median, max, min, empty-dataset count | `STATS <n> <tokens> <unique> <mean> <median> <max> <min> <empty>` |

## Metrics

- Jaccard: `10000 * |A∩B| / |A∪B|` over unique tokens; 0 when both empty.
- Dice: `20000 * |A∩B| / (|A|+|B|)` over unique token sets; 0 when both empty.
- Cosine: `10000 * dot / sqrt(na*nb)` over term-frequency vectors, computed
  exactly with integer square root of `(10000*dot)^2 // (na*nb)`.

## Error codes

`ERR SYNTAX` wrong arity, `ERR ARG` malformed id/token/integer/metric,
`ERR UNKNOWN` unknown verb, `ERR NOENT` missing dataset, `ERR SAME` merge of a
dataset with itself, `ERR CAP` capacity violation (state unchanged),
`ERR NOTHING` undo with empty history. `k` must be an integer in `1..64`.
