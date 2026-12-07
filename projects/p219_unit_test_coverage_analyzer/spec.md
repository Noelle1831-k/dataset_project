# Unit Test Coverage Analyzer — Line Protocol Spec

Engine reads commands from stdin, one per line, writes results to stdout.
Blank lines are ignored. `QUIT` or end of input terminates with exit code 0.
Any invalid command prints a single `ERR <CODE>` line, leaves state untouched
and does NOT push an undo record. All arithmetic is exact integer arithmetic;
coverage is reported in basis points (bps = floor(covered * 10000 / total)).

## State
- Files: unique id (1..24 chars of `A-Z a-z 0-9 _`), total executable lines
  `1..100000`, created in insertion order.
- Unit tests: unique id, a reference to an existing file, and an inclusive line
  range `[a, b]` fully inside `1..total`.
- A file's covered set is the UNION of the ranges of all its live tests.
- Undo journal: inverse records for successful `FILE`, `TEST`, `DROP`.

## Commands
1. `FILE <fid> <lines>` — create a file. Output `OK FILE <fid> <lines>`.
2. `TEST <tid> <fid> <a> <b>` — add a unit test. Output
   `OK TEST <tid> <fid> <covered> <total>` where `<covered>` is the union size
   after the insertion.
3. `DROP <tid>` — delete a test and rebuild the file union. Output
   `OK DROP <tid> <covered> <total>`.
4. `UNDO` — roll back the most recent mutation. Output
   `OK UNDO <FILE|TEST|DROP> <id>`.
5. `COVERAGE <fid>` — output `COVERAGE <fid> <covered>/<total> <bps>`.
6. `GAPS <fid>` — output `GAPS <fid> <count>` then `<count>` lines
   `GAP <lo> <hi>` in ascending order (complement of the covered union).
7. `RANK <k>` — output `RANK <m>` (m = min(k, number of files)), then m lines
   `R <pos> <fid> <bps> <covered>/<total>` sorted by bps ascending then by file
   id ascending (lexicographic, ASCII), then one statistics line:
   `STATS files=<n> covered=<c>/<t> bps=<b> mean=<mb> median=<md> full=<f> empty=<e>`
   where bps/mean/median are floored integers.

## Error codes
- `ERR CMD` — unknown verb.
- `ERR ARGS` — wrong argument count, malformed id or non-integer token.
- `ERR DUP` — duplicate file or test id.
- `ERR NOENT` — unknown file or test id.
- `ERR RANGE` — line number outside `1..total`, or `a > b`.
- `ERR BUSY` — undo target still in use (file still referenced by tests, or
  test id re-used); the journal entry is kept.
- `ERR NOHIST` — undo journal empty.
