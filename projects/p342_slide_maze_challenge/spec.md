# Slide Maze Challenge

A line-oriented deterministic maze engine. Each command reads one line from stdin and writes zero or more lines to stdout. Blank lines are ignored. `QUIT` or EOF exits with status 0; every invalid command prints `ERR <CODE>` and does not terminate the engine.

## Levels

`INIT <id> <rows> <cols> <row1> ... <rowN>` creates a level. IDs are 1-32 characters using letters, digits, `_` or `-`. Dimensions are 1-50 and rows*cols <= 2500. Each row has exactly `cols` cells. Legal cells are `.` empty, `#` wall, `P` player, `E` exit, `*` star and `T` trap. A level must have exactly one `P` and one `E`. A duplicate ID is rejected. At most 50 levels exist at once.

`MOVE <id> <U|D|L|R> <steps>` advances the player one cell at a time, at most `steps` cells (1-99), in the requested direction. A wall or the grid edge stops the slide. Entering a star adds 10 points and removes the star. Entering a trap subtracts 5 points, removes the trap, and stops the slide. Entering the exit adds a 20 point completion bonus, marks the level solved, and stops the slide. Every accepted MOVE increments the move counter by one, even when the first step is blocked. Further MOVEs on a solved level are rejected.

`UNDO <id>` restores the state before the most recent accepted MOVE. Up to 100 states are retained; older snapshots are discarded. `DELETE <id>` removes the level and its history.

`STATE <id>` prints `STATE <id> <PLAYING|SOLVED> <moves> <score> <stars_collected> <traps_hit> <x> <y> <stars_left> <traps_left>`.

`RANK <k>` prints up to k levels (1-100), ordered by solved first, then score descending, moves ascending, and ID ascending. Each row is `RANK <position> <id> <status> <score> <moves>`.

`STATS` prints `STATS levels=<n> solved=<n> playing=<n> stars=<sum> traps=<sum> score_sum=<n> moves_sum=<n> avg_score=<n> avg_moves=<n> best=<id-or-dash>`. Averages are integer truncation toward zero. `best` follows the ranking order.

## Errors

`ERR ARGS`, `ERR BAD_ID`, `ERR EXISTS`, `ERR LIMIT`, `ERR BAD_LEVEL`, `ERR NO_LEVEL`, `ERR BAD_DIR`, `ERR RANGE`, `ERR SOLVED`, `ERR NO_HISTORY`, `ERR UNKNOWN`.
