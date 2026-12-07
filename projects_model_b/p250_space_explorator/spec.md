# p250_space_explorator — Model B Spec

Headless stdin->stdout line protocol over a catalogue of celestial bodies.
All numeric values are exact integers (scaled: distance in 0.1 AU, score 0..10000 bp).

## Entities
Body record: `id name kind orbit_au mass_bp hazard` where
- `id` = `[A-Z][A-Z0-9_]{1,15}`
- `name` = `[A-Za-z0-9_-]{1,20}` (no spaces)
- `kind` = STAR|PLANET|MOON|COMET|ASTEROID|DWARF
- `orbit_au` = integer 0..100000 (hundredths of AU)
- `mass_bp` = integer 1..1000000 (basis points of Earth mass / 100)
- `hazard` = integer 0..100 (impact-hazard index)

## Commands (one per line, tokens separated by single spaces)
1. `REGISTER id name kind orbit mass hazard` -> `OK REGISTERED <id> <count>`
   - `ERR DUP_ID` if id exists.
2. `UPDATE id field value` -> `OK UPDATED <id> <field>=<value>`
   - fields: `name kind orbit mass hazard`. `ERR NOT_FOUND`, `ERR BAD_FIELD`, `ERR BAD_VALUE`.
   - Every successful mutation pushes a journal revision.
3. `REMOVE id` -> `OK REMOVED <id> <count>`; `ERR NOT_FOUND`.
4. `PROBE id [id...]` (1..4 ids) -> one line per id:
   `BODY <id> <kind> <orbit> <mass> <hazard> <tier>`
   tier = `A` if hazard >= 75, `B` if >= 40, `C` if >= 15, else `D`.
   Missing id -> `ERR NOT_FOUND <id>` (keeps going).
5. `QUIZ id hits total` -> `QUIZ <id> <bp> <grade>`
   - `hits`/`total` integers, 0 <= hits <= total, total >= 1, total <= 1000.
   - bp = (hits*10000 + total//2) // total (integer, non-negative).
   - grade: `EXEMPLARY` bp >= 9000, `PROFICIENT` >= 7000, `PASS` >= 5000, else `REMEDIAL`.
   - `ERR BAD_ARG` on range violation; `ERR NOT_FOUND`.
6. `FILTER [kind=<K>] [min_orbit=<N>] [max_orbit=<N>] [min_hazard=<N>] [sort=<orbit|mass|hazard|id>] [desc=<0|1>] [limit=<N>]`
   -> first line `FILTER <matched> <returned>` then `ROW <id> <kind> <orbit> <mass> <hazard>` per row.
   - Unknown key -> `ERR BAD_FIELD`; bad value -> `ERR BAD_VALUE`; limit 0..50 default 50.
   - Sort deterministic tie-break: compare primary key then `id` ascending always.
   - desc=1 reverses primary comparison only; id tie-break stays ascending.
7. `LEADERBOARD n [kind=<K>]` -> `RANK <pos> <id> <score>` lines.
   - score = hazard*100 + mass_bp//1000 + min(orbit_au//100, 1000)  (integer, >=0)
   - sort score desc, id asc; n 1..25.
8. `ROLLBACK steps` -> `OK ROLLBACK <rev> <count>`; steps 1..100; `ERR EMPTY` if nothing to undo.
9. `REPORT` -> `REPORT <count> <stars> <planets> <moons> <comets> <asteroids> <dwarfs> <avg_hazard> <median_orbit> <p90_hazard>`
   - avg_hazard and median_orbit integer floor. Empty catalogue -> `REPORT 0 0 ... 0 0 0`.
10. `INSPECT id` -> `BODY ...` detail plus `HIST <revisions>` and `SCORE <score>`.
11. `EXIT` / `QUIT` / EOF -> exit 0.

## Error policy
Any malformed line prints a single `ERR <CODE>` and continues. Process exits 0 always.
