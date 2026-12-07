# Data Trend Analyzer

Line protocol over stdin/stdout. Blank lines are ignored; EOF or QUIT exits 0.
All values are integers. Every failure prints `ERR <CODE>` and leaves state unchanged.

## Commands
- `CREATE <id> <name> <v1,v2,...>`: id 1..1000000, unique; name 1..24 chars `[A-Za-z0-9_-]`; 2..512 values in [-1000000,1000000]. Prints `OK CREATE <id> <len>`.
- `SET <id> <pos> <value>`: pos 0..len. pos==len appends (max 4096 points), otherwise overwrites. Prints `OK SET <id> <len>`.
- `DELETE <id>`: removes an existing series. Prints `OK DELETE <id>`.
- `UNDO`: restores the state before the latest successful mutation; undo is not itself undoable. Prints `OK UNDO <series_count>`.
- `TREND <id> [window]`: analyzes the last window (default all, 2..len). Direction uses score threshold +/-100 basis points.
- `RANK <k> <UP|DOWN|FLAT|ALL>`: filters by direction and emits at most k rows. UP/DOWN/ALL sort score descending, FLAT special; ties by lower volatility then id.
- `STATS`: aggregate counts, integer mean length, lower/truncated median of latest values, and best series.

## TREND output
`OK TREND <id> <name> window=<w> first=<v> last=<v> delta=<d> dir=<UP|DOWN|FLAT> score=<bp> vol=<avg_abs_change>`

score = trunc(delta*10000/gross_abs_movement), or 0 when gross is 0. vol = floor(gross/(w-1)).
