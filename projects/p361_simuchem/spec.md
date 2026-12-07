# SimuChem — Line Protocol Spec

All numeric output is integer (energy in kJ/mol, scaled to integers). All input
is line-based on stdin. Blank lines are ignored. `QUIT` or EOF exits code 0.
Every invalid input prints `ERR <CODE>` on stdout and keeps the engine alive.

## Commands

### SPECIES <id> <atoms> <bond_energy> <entropy> <barrier>
Register a chemical species. `id` is a lowercase alphanumeric token (1..16 chars
starting with a letter). `atoms` 1..999, `bond_energy` 0..100000, `entropy`
0..10000 (basis points), `barrier` 0..100000 (activation energy).
Re-registering an existing id replaces its parameters (kept in same slot).
Errors: `ERR BADARG`, `ERR DUP` (id already used in a *different* record is not
possible — re-register is allowed), `ERR LIMIT` if 64 species exist and id is new.

### RUN <reactantId> <catalystId> <tempC> <pressureKPa> <catalystFactor>
Simulate one reaction run. `tempC` in 0..2000, `pressureKPa` in 1..10000,
`catalystFactor` in 0..1000 (basis points of barrier reduction, 0..1000).
Both species must exist and be distinct unless catalyst accepted. Compute:

- `deltaE = reactant.bondEnergy - catalyst.bondEnergy` (integer, may be negative)
- `barrierEff = reactant.barrier * (1000 - catalystFactor) / 1000` (floor, non-negative)
- `activation = barrierEff + reactant.entropy + (tempC * 3) + (pressureKPa // 50)`
- `rate = (atoms_r + atoms_c) * 1000 + activation` ; capped at 10,000,000
- `yieldPct = 0` if `activation >= 90000` else `min(100, (activation * 100) / 90000)`
- `verdict` = `EXERGIC` if deltaE > 0, `ENDERGIC` if deltaE < 0 else `NEUTRAL`

Each RUN appends a record with an auto-incrementing `runId` starting at 1.
Error: `ERR NOENT` unknown species, `ERR BADARG` range/type, `ERR LIMIT` if 512
live records exist.

### UNDO
Revert the most recent successful state change: either removes the last RUN
record, or restores the previous SPECIES record (or removes a newly added one).
Prints `OK UNDO <kind>` where kind is `RUN` or `SPECIES`. Errors: `ERR EMPTY`.

### SHOW <runId>
Print the record: `RUN <id> <reactant> <catalyst> <deltaE> <activation> <rate> <yieldPct> <verdict>`
Errors: `ERR NOENT`.

### LIST [<verdictFilter>]
Without filter, prints `COUNT <n>` then one line per live run in ascending runId,
same format as SHOW. With filter (`EXERGIC|ENDERGIC|NEUTRAL`), only matching.
Errors: `ERR BADARG` on unknown filter.

### TOP <k> <key>
Rank live runs by `key` in `RATE|YIELD|ACTIVATION|DELTA`. Ranking is descending
by primary integer key; ties broken by ascending runId. Print `TOP <n>` where n
is min(k, live count), then one line per entry: `RANK <pos> <runId> <keyValue>`.
`k` must be 1..1000. Errors: `ERR BADARG`.

### STATS
Print aggregate statistics over live runs:
```
STATS <count>
ID <firstRunId> <lastRunId>       (0 0 when empty)
SUM <rateSum> <absDeltaSum> <activationSum>
MEAN <meanRate> <meanActivation>   (floor division; 0 0 when empty)
MEDIAN <medianRate>                (lower median for even count; 0 when empty)
MAX <maxRate> <maxActivation>
MIN <minRate> <minActivation>
VERD <exergicCount> <endergicCount> <neutralCount>
```
Errors: none.

### RESET
Clears all runs, species and history. Prints `OK RESET`.

## Error codes
`ERR BADARG` syntax/type/range, `ERR NOENT` missing entity, `ERR EMPTY` undo on
empty history, `ERR LIMIT` capacity exceeded.

## Determinism
Integer arithmetic only. Floor division only on non-negative values except
`deltaE` which is never divided. UTF-8 output, LF line endings.
