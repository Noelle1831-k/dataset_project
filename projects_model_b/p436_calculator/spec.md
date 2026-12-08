# p436_calculator — Calculator+ (Model-B spec)

## Concept
A headless, register-based calculator engine. Every entity is a **CALC record**: a named
slot holding an exact integer value expressed in **micro-units** (1 unit = 1000000 mu).
All arithmetic is integer-exact so Python / JS / C++ / C agree bit-for-bit. No floats on
the wire, no rounding ties, no negative floor-division ambiguity.

## Entities
A CALC record has:
- `id`      : integer >= 1, assigned sequentially by the registry, never reused
- `name`    : token, `[A-Za-z0-9_]+`, max 24 chars, unique among live records
- `kind`    : one of `RAW`, `SCI`, `CONV`, `PCT` (calculation class)
- `value`   : signed 64-bit integer, magnitude capped at 10^15
- `status`  : `ACTIVE` or `ARCHIVED`
- `ops`     : count of successful mutations applied to the record
- `rev`     : revision stamp, incremented on every accepted mutation

## Wire protocol
One command per line, whitespace separated. Blank lines ignored. `EXIT` / `QUIT` / EOF exit 0.
Output is one or more lines per command. Errors print exactly `ERR <CODE>` and never abort
the session; every error is followed by a working session (recovery must be possible).

### Commands
1. `REGISTER <name> <kind> <value>`
   - Validates name/kind/value. Rejects duplicate name with `ERR DUP_NAME`.
   - Creates the record, logs a journal entry, prints `OK REGISTER <id> <name> <kind> <value>`.
2. `UPDATE <id> <field> <value>`
   - `field` in `name|value|status|kind`. Applies policy, bumps `ops`/`rev`, journals.
   - Prints `OK UPDATE <id> <field> <newvalue> <ops>`.
3. `REMOVE <id>`
   - Archives a live record (status becomes `ARCHIVED`), journals, prints
     `OK REMOVE <id> <name>`. Removing an archived record yields `ERR ALREADY_ARCHIVED`.
4. `ROLLBACK <n>`
   - Reverts the last `n` accepted journal mutations (1..64). Prints
     `OK ROLLBACK <n> <remaining>`. Insufficient journal depth -> `ERR NO_HISTORY`.
5. `FILTER <kind|ALL> <status|ALL> <op> <value>`
   - `op` in `EQ|NE|LT|LE|GT|GE`. Sorted by `value desc, id asc`. Prints a header
     `FILTER <count>` then one line per record: `<id> <name> <kind> <value> <status>`.
6. `LEADERBOARD <k> <kind|ALL>`
   - Top-k by `value desc, id asc`, k clamped 0..20. Prints `LEADERBOARD <count>` then
     `<rank> <id> <name> <value>`.
7. `REPORT [kind|ALL]`
   - Statistics over live ACTIVE records, integer-only: count, sum, min, max, mean
     (floor toward zero), median (lower-middle for even counts), p90 (nearest-rank),
     outliers (|value - mean| >= 2 * mean_abs_dev). Prints a `REPORT ...` block.
8. `INSPECT <id>`
   - Prints `INSPECT <id> <name> <kind> <value> <status> <ops> <rev>` or `ERR NOT_FOUND`.
9. `EXIT` / `QUIT` — terminate with exit code 0.

### Unit conversion sub-language (CONV kind)
`REGISTER <name> CONV <value>` stores micro-units. `UPDATE <id> value <n>` may use the
suffix form `conv:<from>:<to>:<n>`? No — suffixes are deliberately not accepted; conversion
is expressed through the `CONV` policy table applied at REGISTER time via the optional
fifth token `unit=<U>`, where `<U>` is one of `M|CM|MM|KM|IN|FT`. The stored micro-unit
value is `n * factor(U)` with integer factors:
`M=1000000, CM=10000, MM=1000, KM=1000000000, IN=25400, FT=304800`.
Unknown unit -> `ERR BAD_UNIT`.

### Percentage policy (PCT kind)
`REGISTER <name> PCT <basis_points>` where basis points are `0..10000`, interpreted as
`bp/10000` of a notional 1,000,000 mu base. Stored value is `(1000000 * bp) / 10000`
computed with non-negative integer division. `bp` outside range -> `ERR BAD_RANGE`.

### SCI policy (SCI kind)
`REGISTER <name> SCI <mantissa>:<exp>` where mantissa is a signed integer with
`|mantissa| <= 10^9` and exponent `-9..9`. Stored value is
`mantissa * 10^exp` for `exp >= 0`, and truncated-toward-zero integer division
`mantissa / 10^(-exp)` for `exp < 0`. Malformed -> `ERR BAD_SCI`.

## Error codes
`ERR SYNTAX`, `ERR BAD_ARG`, `ERR BAD_NAME`, `ERR BAD_KIND`, `ERR BAD_VALUE`,
`ERR BAD_RANGE`, `ERR BAD_UNIT`, `ERR BAD_SCI`, `ERR BAD_FIELD`, `ERR BAD_OP`,
`ERR DUP_NAME`, `ERR NOT_FOUND`, `ERR ALREADY_ARCHIVED`, `ERR NO_HISTORY`,
`ERR TOO_MANY`, `ERR UNKNOWN_CMD`.

## Determinism & parity rules
- All values are integers; no float formatting anywhere.
- Division is always `abs(a) / abs(b)` with an explicit sign, i.e. truncation toward zero.
- Sorting is always `value desc, id asc` (stable, total order because ids are unique).
- Journal is append-only; ROLLBACK pops exactly `n` entries and replays prior state.
- Journal capacity 64; exceeding it drops the oldest entry (still replayable because each
  entry stores a full before/after image).
