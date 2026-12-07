# Music Loop Creator — Model-B Contract

A deterministic symbolic loop workstation. All state is integer data; the CLI reads
whitespace-separated `COMMAND key=value` lines from standard input and writes canonical
result lines to standard output. Blank lines are ignored. `EXIT` and `QUIT` stop with code 0.

## Entities
A loop has a unique id, one instrument (`drum`, `bass`, `synth`, `pad`), tempo (40..240),
step count (4..64 and divisible by 4), and up to 64 grid cells. A cell stores a MIDI note
(0..127) and velocity (1..127); a step is empty until placed. Resizing preserves surviving
cells and drops cells beyond the new length.

## Commands
- `DEFINE id=<id> instrument=<name> tempo=<int> steps=<int>`
- `PLACE id=<id> step=<int> note=<int> vel=<int>`
- `CLEAR id=<id> step=<int>`
- `UPDATE id=<id> [tempo=<int>] [steps=<int>]` (at least one field)
- `FILTER [instrument=<name>|all] [tempo_min=<int>] [tempo_max=<int>] [sort=id|tempo|density|energy|hits] [top=<int>]`
- `REPORT [id=<id>]` (detail for one loop, aggregate otherwise)
- `ROLLBACK n=<int>` (restore the state before the last n successful mutations)

## Derived integers
`hits` = occupied cells. `energy` = sum of velocities. `density_bp` = hits*10000/steps
using non-negative floor division. Detail reports add weighted mean note, peak velocity,
and pitch span. Aggregate reports use floor averages and the lower-middle median tempo.
Ranking ties resolve by id ascending. Every invalid input returns one `ERR <CODE>` line
and does not terminate the process.
