# SportGame Training Planner — CLI Spec

Pure stdin -> stdout, one command per line, tokens separated by whitespace.
Blank lines are ignored. `QUIT` or EOF terminates with exit code 0.
All arithmetic is exact integer arithmetic (no floats anywhere).

## State
- `athlete` : name token, `sport` : name token, `capacity` : fatigue budget (int)
- `items`   : ordered plan entries keyed by an auto-increment id starting at 1
- `history` : undo stack of the last 200 mutating actions

## Derived quantities (per item)
- `volume  = sets * reps`
- `tonnage = sets * reps * load`
- `cost    = (sets * reps * (50 + load)) // 100`   (non-negative floor division)

## Commands
| Command | Form | Notes |
|---|---|---|
| INIT   | `INIT <athlete> <sport> <capacity>` | capacity 1..100000; clears items + history, next id = 1 |
| ADD    | `ADD <name> <sets> <reps> <load>`   | sets 1..20, reps 1..100, load 0..500; fails if cost budget exceeded |
| UPDATE | `UPDATE <id> <sets> <reps> <load>` | same ranges; budget recomputed as `used - old + new` |
| DEL    | `DEL <id>`                          | removes the item, keeps its payload for undo |
| UNDO   | `UNDO`                              | replays the inverse of the most recent mutation |
| LIST   | `LIST [mincost]`                    | items with `cost >= mincost` (default 0), ascending id |
| TOP    | `TOP <k>`                           | rank by tonnage desc, then cost desc, then id asc |
| STATS  | `STATS`                             | `<count> <volume> <tonnage> <cost> <meanvol> <medton> <maxton>` |
| STATE  | `STATE`                             | `STATE <athlete> <sport> <capacity> <used> <count>` |
| QUIT   | `QUIT`                              | exit 0 (EOF also exits 0) |

## Errors (printed on stdout, exit code stays 0)
`ERR SYNTAX` (unknown command / wrong arity), `ERR ARG` (non-integer or out of range),
`ERR NOINIT` (state command before INIT), `ERR NOTFOUND` (unknown id),
`ERR CAPACITY` (plan cost would exceed capacity), `ERR NO_UNDO` (empty history).

## Output formats
- `ITEM <id> <name> <sets> <reps> <load> <cost>`
- `EMPTY` when a LIST filter matches nothing
- `RANK <pos> <id> <name> <tonnage>` (pos starts at 1)
- `OK ADD <id>` / `OK UPDATE <id>` / `OK DEL <id>` / `OK UNDO <kind> <id>` / `OK INIT`

## Ties and medians
Tonnage median uses the lower-middle element for odd counts and the integer
mean of the two middle elements for even counts. Ties in TOP always fall back
to ascending id so ordering is total and deterministic.
