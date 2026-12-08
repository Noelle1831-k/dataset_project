# Racing Showdown — Model B

A deterministic stdin/stdout racing simulation. Seven domain commands plus `EXIT`/`QUIT`.
All arithmetic uses signed 64-bit integer values; no clocks, files, network or randomness.

## Commands

- `INIT track=<1000..5000> laps=<1..20> grip=<20..100>` resets the complete race.
- `REGISTER id=<name> team=<name> speed=<1..100> grip=<1..100> boost=<1..100>` adds a racer.
- `STRATEGY id=<name> mode=<PACE|ATTACK|CONSERVE> aggression=<0..100>` changes a live racer.
- `STEP n=<1..20>` advances deterministic ticks and prints per-tick events and car telemetry.
- `STANDINGS [team=<name>] [min_score=<0..1000000>] [sort=<score|dist|energy>] [top=<1..128>]`
  prints a ranked leaderboard and integer aggregate metrics.
- `INSPECT id=<name>` prints one racer's complete state.
- `UNDO [steps=<1..50>]` restores journal snapshots, most recent first.
- `EXIT` or `QUIT` ends input with status 0; EOF is equivalent.

## Tick model

Each active car gains distance from a power rating derived from speed, grip, boost,
track grip, aggression and drive mode. Obstacle indices, energy consumption, boost
events and lap bonuses are all deterministic. Cars finish when total race distance is
reached; finishing order is distance descending then id ascending. Scores combine
distance, lap and placement points. The journal stores a full state snapshot before each
successful mutating command, enabling exact rollback.

## Output conventions

Successful commands emit canonical `OK` or report lines. Invalid input emits exactly
one `ERR <CODE>` line and leaves state unchanged. All commands exit 0.
