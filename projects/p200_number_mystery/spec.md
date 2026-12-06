# Number Mystery — CLI Protocol Spec

Deterministic stdin->stdout puzzle engine. Blank lines are ignored. `QUIT` or EOF exits 0.
Every output line ends with `\n`. All arithmetic is exact integer arithmetic (no floats).

## Level model
`LEVEL <id> <GEN> <OP> <a> <b> <n>` creates a puzzle named `<id>` (ASCII alnum + `_`, 1..16 chars,
case-insensitive, stored upper-case). `GEN` in `LIN|ALT|GEO|FIB`, `OP` in `SUM|PRODX|MAXGAP|CNTEVEN`,
`0<=a<=1000`, `0<=b<=1000`, `1<=n<=60`, at most 64 live levels.

Sequence generation (MODS = 1000003):
- `LIN`: v0 = a, v[i] = (v[i-1] + b) % MODS
- `ALT`: i even -> (a + (i/2)*b), i odd -> a - ((i/2)+1)*b, then abs(value) % MODS
- `GEO`: v0 = a % MODS, mult = b % 97 + 1, v[i] = (v[i-1] * mult) % MODS
- `FIB`: v0 = a % MODS, v1 = (a + b) % MODS, v[i] = (v[i-1] + v[i-2]) % MODS

Answer (MODP = 1000000007):
- `SUM` = sum of sequence; `PRODX` = product of sequence % MODP
- `MAXGAP` = max |v[i]-v[i-1]| (0 when n == 1); `CNTEVEN` = count of even terms

## Commands
1. `LEVEL ...` -> `LEVEL <id> ready`
2. `SHOW <id>` -> `LEVEL <id> <GEN> <OP> <n> <status> <attempts> <hints> <score>` then `SEQ <v0> ... <vn-1>`
   where status is `SOLVED` or `OPEN`.
3. `ANSWER <id> <value>` -> correct: `CORRECT <id> <points> answer=<answer> total=<score-sum>`;
   wrong: `WRONG <id> <attempts>` (attempts increments).
   `points = max(1, 100 + 10*n - 25*hints - 8*attempts_before)`.
4. `HINT <id>` -> `HINT <id> <used> GEN=<GEN> OP=<OP> N=<n>` (used 1),
   `HINT <id> 2 PARITY=<EVEN|ODD> DIGITS=<len>` (used 2), `HINT <id> 3 MOD100=<answer%100>` (used 3).
   Max 3 hints per level; hints on solved level is an error.
5. `UNDO` -> `UNDO <KIND> <id>` restoring the previous state of the latest LEVEL/ANSWER/HINT
   mutation; `ERR NO_UNDO` when the stack is empty (stack depth 100).
6. `LIST <FILTER>` with FILTER in `ALL|SOLVED|UNSOLVED|LIN|ALT|GEO|FIB` ->
   `LIST <filter> <count>` then per level ascending id: `LEVEL <id> <GEN> <OP> <status> <score>`
7. `TOP <k>` (1<=k<=50) -> `TOP <count>` then `RANK <i> <id> <score> <attempts>` for solved levels,
   score descending then id ascending.
8. `STATS` -> `STATS levels=<n> solved=<s> unsolved=<u> score=<sum> mean=<sum/live-levels floor>
   max=<max solved score> hints=<total hints> attempts=<total attempts>`

## Errors
Errors print exactly one `ERR <CODE>` line and never change state:
`ERR SYNTAX`, `ERR UNKNOWN_CMD`, `ERR DUP_ID`, `ERR NO_LEVEL`, `ERR BAD_RULE`, `ERR RANGE`,
`ERR LIMIT`, `ERR HINT_LIMIT`, `ERR SOLVED`, `ERR BAD_VALUE`, `ERR BAD_K`, `ERR BAD_FILTER`, `ERR NO_UNDO`.
Exit code stays 0 for all error paths.
