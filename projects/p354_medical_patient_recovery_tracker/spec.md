# Medical Patient Recovery Tracker — Line Protocol Spec

All numeric values are integers. No floating point is used anywhere.
Each stdin line is one command. Blank lines are ignored. `EOF` or `QUIT` exits 0.
Malformed commands print `ERR <CODE>` on stdout and exit code stays 0.

## Patient record
A patient has: `id` (string, no spaces), `name` (string, no spaces),
`age` (int 0..130), `plan` (one of `cardiac`, `ortho`, `neuro`, `resp`),
adherence `adh` (int 0..10000 basis points), therapy `phy` (int 0..10000),
followup `fol` (int 0..10000).
`score` = (adh*4 + phy*3 + fol*3) // 10  -> int 0..10000.
`tier` = score >= 9000 -> `A`; >= 7500 -> `B`; >= 6000 -> `C`; else `D`.

## Commands
1. `ADD <id> <name> <age> <plan> <adh> <phy> <fol>` — create. Duplicate id -> `ERR DUP`.
2. `MILESTONE <id> <kind> <value>` — kind in {`adh`,`phy`,`fol`}; sets that field to
   value (0..10000), replacing the previous value. Missing id -> `ERR NOENT`.
3. `UPDATE <id> <field> <value>` — field in {`name`,`age`,`plan`}. Missing id -> `ERR NOENT`.
4. `DEL <id>` — remove. Missing -> `ERR NOENT`.
5. `UNDO` — revert the last mutating command (ADD/MILESTONE/UPDATE/DEL). Empty stack -> `ERR EMPTY`.
6. `QUERY <plan|*> <field> <op> <value>` — field in {`age`,`adh`,`phy`,`fol`,`score`},
   op in {`lt`,`le`,`eq`,`ge`,`gt`}. Prints matching ids sorted ascending by id,
   space separated, or `NONE`.
7. `RANK <k> <field>` — top k by field desc, ties by id asc. field as QUERY.
   Prints `<id> <value>` per line; `NONE` if store empty. k clamped to size.
8. `STATS [plan]` — prints `COUNT n`, `AVG_SCORE v`, `MEDIAN_SCORE v`,
   `MIN_SCORE v`, `MAX_SCORE v`, `TIERS A a B b C c D d`, `TOP <id> <score>`.
   `AVG_SCORE` is integer floor of sum/count. `MEDIAN_SCORE` is the lower median
   (sorted[(n-1)//2]) for determinism. Empty selection prints `COUNT 0` then
   `NONE` lines for the rest, and `TOP NONE`.

## Errors
`ERR ARGS` (wrong arity/type), `ERR PLAN` (bad plan), `ERR FIELD` (bad field),
`ERR OP` (bad op), `ERR RANGE` (value out of range), `ERR DUP`, `ERR NOENT`,
`ERR EMPTY`, `ERR KIND` (bad milestone kind).
