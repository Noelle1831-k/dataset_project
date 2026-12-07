# Night Sky Stargazer — Model B

`stdin` line protocol. Blank lines are ignored. `EXIT` and `QUIT` stop with status 0.
Every error is one line beginning with `ERR` and also exits with status 0.

## Records

`id kind magnitude ra dec constellation`

- id: 1..16 chars, letters/digits/underscore
- kind: STAR, PLANET, GALAXY or NEBULA
- magnitude: integer 0..3000 (lower is brighter)
- ra: integer 0..35999 (centi-degrees)
- dec: integer -9000..9000 (centi-degrees)
- constellation: 1..20 chars, A-Z/0-9/underscore/hyphen

## Commands

- `REGISTER id kind magnitude ra dec constellation` -> `OK REGISTERED id`
- `UPDATE id field=value ...` with fields kind, magnitude, ra, dec, constellation
  -> `OK UPDATED id`; the whole update is rejected if any field is invalid.
- `REMOVE id` -> `OK REMOVED id`
- `ROLLBACK n` -> restore the snapshot before the last n mutations, or `ERR ROLLBACK_RANGE`.
- `FILTER [kind=K] [constellation=C] [mag_min=N] [mag_max=N] [ra_min=N] [ra_max=N] [dec_min=N] [dec_max=N]`
  prints `FILTER count` then records sorted by magnitude ascending, id ascending.
- `LEADERBOARD n` prints `LEADERBOARD count` then the brightest n records in the same order.
- `REPORT` prints one `key=value` line:
  `REPORT count=N star=N planet=N galaxy=N nebula=N mean_mag=N median_mag=N north=N`
- `EXIT` / `QUIT` -> stop.

## Errors

`ERR SYNTAX`, `ERR BAD_ID`, `ERR BAD_VALUE`, `ERR BAD_FIELD`, `ERR EXISTS`,
`ERR NOT_FOUND`, `ERR ROLLBACK_RANGE`, `ERR CAPACITY`, `ERR UNKNOWN_COMMAND`.

All numeric reductions use non-negative floor arithmetic. Ties are always resolved by
ascending id. The CLI has no clock, randomness, file input or network access.
