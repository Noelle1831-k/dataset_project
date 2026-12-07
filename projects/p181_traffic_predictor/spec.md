# Traffic Predictor — headless line protocol engine

Reads lines from stdin until `QUIT` or EOF. Blank lines are ignored. Every
invalid input prints `ERR <CODE>` on stdout and the process still exits 0.

All arithmetic is exact integer arithmetic. No floating point is used anywhere.

## Commands

| Command | Arguments | Success output |
| --- | --- | --- |
| `ADD` | `id name class lanes length_m` | `OK ADD <id>` |
| `OBS` | `id hour vehicles speed_kph occupancy_bp` | `OK OBS <id> <hour> <vehicles>` |
| `DEL` | `id` | `OK DEL <id>` |
| `PREDICT` | `id hour` | `PRED <id> <hour> <risk_bp> <level>` |
| `RANK` | `k` | `RANK <pos> <id> <peak_hour> <risk_bp>` ... `TOTAL <n>` |
| `QUERY` | `class_or_* min_len max_len` | `SEG <id> <name> <class> <lanes> <len>` ... `TOTAL <n>` |
| `STATS` | `id` | `STATS <id> <n> <vehicles> <mean_speed> <peak_hour> <mean_occ>` |
| `UNDO` | none | `OK UNDO <TYPE>` |

`class` is one of `local`, `arterial`, `highway`, `express`.

## Domains

* id: 1..1000000, unique, at most 256 segments live.
* name: 1..31 chars of `[A-Za-z0-9_-]`.
* lanes: 1..8. length_m: 10..100000.
* hour: 0..23. vehicles: 0..100000. speed_kph: 0..200. occupancy_bp: 0..10000.
* One observation slot per `(segment, hour)`; a second `OBS` replaces it and is undoable.

## Risk model (integer only)

Free flow speed by class: local 40, arterial 55, highway 90, express 110 km/h.
Base fallback risk by class: local 3000, arterial 3600, highway 3200, express 2800.

For an observation `o` of segment `s`:

```
deficit = (free - o.speed) * 10000 / free      (only if o.speed < free, capped 10000)
density = o.vehicles * 10000 / (s.lanes * 1200) (capped 10000)
obs_risk = (o.occ * 6 + deficit * 3 + density) / 10   (floor, capped 0..10000)
```

For a target hour, observations within a cyclic distance `d <= 3` contribute
kernel weight `4 - d` (`d = min(|h-oh|, 24-|h-oh|)`):

```
base = sum(w * obs_risk) / sum(w)     (floor; class fallback when sum(w) == 0)
exposure = min(600, (length_m / 500) * 60)
peak: hour 7..9 -> +900, hour 17..19 -> +1100, hour 0..4 -> -700
risk = clamp(base + exposure + peak, 0, 10000)
```

Levels: `>=8000 SEVERE`, `>=6000 HIGH`, `>=4000 MODERATE`, `>=2000 LIGHT`, else `CLEAR`.

`RANK k` sorts live segments by peak risk (max of the 24 hourly forecasts)
descending, ties broken by ascending id, and prints at most `k` rows.

`QUERY` sorts matches by ascending length_m then ascending id.

`STATS` reports the observation count, total vehicles, floor mean speed, the
hour holding the most vehicles (smallest hour on ties, `-1` when empty), and
floor mean occupancy.

## Error codes

`ARG` wrong argument count, `TYPE` non-integer / malformed token,
`RANGE` out of domain, `DUP` duplicate id, `FULL` segment capacity reached,
`NOTFOUND` unknown id, `EMPTY` undo with empty history, `CMD` unknown command.

## Undo

`ADD` is undone by removing the segment, `DEL` by restoring the removed
segment with its observations, `OBS` by restoring the previous occupant of the
slot (or clearing it when the slot was new). History depth is 256.
