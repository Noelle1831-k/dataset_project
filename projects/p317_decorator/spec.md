# Decorator CLI

A deterministic symbolic decoration-layout engine. It manages reusable templates
(patterns, borders, frames and ornaments) and placements on an unbounded integer
canvas. Every placement derives its footprint from the template footprint and an
integer scale. No graphics/UI libraries or floating-point geometry are used.

## Commands

| Command | Meaning |
|---|---|
| `DEF <asset> <kind> <w> <h> <color>` | Define a template. `kind` is `border`, `frame`, `ornament` or `pattern`. `1<=w,h<=1000`; color is lowercase letters. |
| `ADD <deco> <asset> <x> <y> <scale>` | Place a template at non-negative coordinates with scale `1..10`. |
| `MOVE <deco> <x> <y>` | Move an existing placement. |
| `SCALE <deco> <scale>` | Change an existing placement's scale. |
| `DEL <deco>` | Delete an existing placement. |
| `UNDO <n>` | Roll back the last `n` successful state-changing commands (`1<=n<=history depth`). |
| `QUERY list` | List all placements, ordered by id, with derived geometry. |
| `QUERY filter <kind\|color\|asset> <value>` | Filter placements by one exact field, ordered by id. |
| `QUERY box <x1> <y1> <x2> <y2>` | List placements whose footprint intersects the inclusive box. |
| `QUERY find <deco>` | Show one placement. |
| `QUERY top <k> [kind]` | Rank placements by area descending, then id ascending. |
| `QUERY hist <kind\|color>` | Histogram buckets, count descending then value ascending. |
| `QUERY stats` | Aggregate statistics over current placements. |

Identifiers are 1--20 ASCII letters/digits/underscores. Integers may carry a
leading sign but ranges reject negative results. Blank lines are ignored;
`QUIT` or end-of-input exits with status 0.

## Output protocol

Successful mutations print `OK ...`. Queries print a header followed by records:
`COUNT`, `TOP`, `HIST`, `STATS`, `DECO` or `FOUND`. A record is
`D <id> <asset> <kind> <color> <x> <y> <scale> <area>`; ranked records are
`R <rank> <id> <area>`. `area = w*h*scale*scale`. `STATS` uses integer floor
mean and the lower median, and prints zeroes for an empty collection.

Invalid syntax, duplicate/missing ids, or out-of-range values print a stable
`ERR <CODE>` line and leave all state and history unchanged. Codes include
`ARGS`, `FORMAT`, `DUP`, `MISSING`, `RANGE`, `KIND`, `FIELD`, `UNDO`, `CMD`.
Every response exits 0; malformed input never crashes the engine.
