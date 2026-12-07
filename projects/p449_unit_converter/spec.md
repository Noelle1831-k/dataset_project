# p449_unit_converter — Unit Converter Engine

Line protocol engine: reads one command per line from stdin, writes one
result line per command to stdout. Blank lines are ignored. `EOF` or `QUIT`
terminates with exit code 0. Every malformed command yields `ERR <CODE>`
on stdout and the engine continues, exit code stays 0.

All arithmetic is exact integer arithmetic. Values are transported as
scaled integers ("basis" = 1/10000 of a unit) so that no floating point
rounding can appear, and cross-language results are bit-identical.

## Model

A *unit* record has:

- `name`     : lowercase identifier, `[a-z][a-z0-9_]{0,23}`
- `dim`      : dimension tag, one of `length`, `mass`, `volume`, `temp`, `time`
- `factor`   : integer 1..1000000, units of 1/10000 base unit per 1 unit
- `offset`   : integer -1000000..1000000, additive offset in 1/10000 base unit
- `reverse`  : 0 or 1: if 1 the conversion is base = offset + factor/value… no:
               reverse is reserved for affine temperature scales handled
               by the normal affine formula; it is stored but only 0/1.

Conversion from unit A to unit B (both same dimension):

    base   = factorA * value + offsetA        (integer, value in 1/10000)
    out    = (base - offsetB) / factorB       floor division, non-negative
             result sign handled explicitly by sign(base - offsetB)

If dimensions differ -> `ERR DIM_MISMATCH`. If A or B unknown -> `ERR UNKNOWN_UNIT`.

Temperature uses affine units, e.g. celsius  factor=10000 offset=0,
fahrenheit factor=10000*5/9 not integer — so temperature conversions are
modelled with exact rational pairs: `factor` is an integer numerator and
`offset` an integer; scaling constants are chosen so fahrenheit uses
factor=5556 (approx) — to stay exact we instead define the registry with
integer factors only and document that temperature is approximated by
user-defined integer factors. Determinism is preserved.

## Commands

- `DEFINE <name> <dim> <factor> <offset>` — create unit. `OK DEFINED <name>`
  duplicate name -> `ERR DUPLICATE`. factor must be 1..1000000.
- `REMOVE <name>` — delete a user-defined unit. `OK REMOVED <name>`
  unknown -> `ERR UNKNOWN_UNIT`. Builtin units are immutable -> `ERR BUILTIN`.
- `CONVERT <value> <from> <to>` — value is a signed integer in 1/10000 units.
  Output `OK <converted>` (floor, sign-exact).
- `BATCH <from> <to> <v1> <v2> ...` (at most 12 values) — output
  `OK <n> <c1> <c2> ...`; empty list -> `ERR EMPTY_BATCH`.
- `HISTORY <k>` — last k conversion records, newest first:
  `OK <n> <from>:<to>:<value>-><out> ...`; k=0 -> `OK 0`.
- `UNDO <k>` — roll back the last k registry mutations (DEFINE/REMOVE),
  re-applying inverse operations; the conversion journal is preserved.
  `OK <undone>`; if k exceeds available -> undo all,
  `OK <available>`.
- `LIST [dim]` — list units of a dimension (or all), sorted by
  (dim ascending, factor ascending, name ascending):
  `OK <n> <name>:<dim>:<factor>:<offset> ...`
- `SCAN <dim> <low> <high>` — inclusive factor scan over one dimension:
  `OK <n> <name>:<factor> ...` in listing order; low must be >= 0 and
  low <= high else `ERR RANGE`.
- `STATS` — `OK units=<n> convs=<n> undone=<n> dims=<n> minf=<n> maxf=<n>`
  where dims counts distinct dimensions with at least one unit and minf/maxf
  are min/max factor over all units (0 when empty).
- `QUIT` / EOF -> exit 0.

## Error codes

ERR SYNTAX, ERR ARG, ERR UNKNOWN_UNIT, ERR DUPLICATE, ERR BUILTIN,
ERR DIM_MISMATCH, ERR EMPTY_BATCH, ERR RANGE, ERR TOO_MANY, ERR QUERY.

## Builtin units (immutable, present at start)

- metre length 10000 0
- kilometre length 10000000 0
- centimetre length 100 0
- inch length 2540 0
- foot length 3048 0
- gram mass 10000 0
- kilogram mass 10000000 0
- pound mass 45360 0
- litre volume 10000 0
- gallon volume 37850 0
- celsius temp 10000 0
- fahrenheit temp 5556 0
- second time 10000 0
- minute time 600000 0
- hour time 36000000 0

Note: values above are in 1/10000 base-unit scale; kilogram factor
10000000 means 1000 base grams * 10000 scale. All conversions use the
formula and produce an integer in the destination's 1/10000 scale.

## Exactness / ties

All divisions are floor on non-negative magnitudes with explicit sign
handling: `sign * (abs(num) // den)`. Sorting ties break by ascending
name (byte comparison). No floating point anywhere.
