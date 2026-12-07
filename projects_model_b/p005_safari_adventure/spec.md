# Safari Adventure (Model-B CLI Specification)

A deterministic, turn-based safari expedition. All values are non-negative integers.
Input is stdin; output is stdout. Blank lines are ignored. `EXIT` and its alias `QUIT`
end the session with status 0.

## Commands
| Command | Form | Effect |
|---|---|---|
| INIT | `INIT [energy=N] [supplies=N] [days=N]` | Start/reset expedition (defaults 120,40,8). |
| REGISTER | `REGISTER id=N species=S zone=Z count=N distance=N` | Add a wildlife sighting. |
| ACT | `ACT PHOTO id=N shots=N` / `ACT CONSERVE id=N effort=N` | Photograph or protect a sighting. |
| QUERY | `QUERY [species=S] [zone=Z] [min_count=N] [min_value=N] [sort=id|value|count|species] [order=asc|desc] [limit=N] [mode=list|leaderboard]` | Filter and rank sightings. |
| ROLLBACK | `ROLLBACK [steps=N]` | Restore the state before the last N successful mutations. |
| REPORT | `REPORT` | Print expedition state and aggregate statistics. |
| EXIT | `EXIT` or `QUIT` | End input processing, exit code 0. |

Species: LION, ELEPHANT, RHINO, CHEETAH, GIRAFFE, ZEBRA, HIPPO.
Zones: NORTH, SOUTH, EAST, WEST.

## Deterministic rules
- Sighting value: `base[species] * count + 2 * max(0, 30 - distance)`.
- Registration costs `1 + distance // 10` energy and 1 supply; 1 day.
- A sighting supports at most `2 * count` photo shots.
- Photo costs 1 energy and 2 supplies per shot, 1 day; credits are
  `shots * max(1, value // 8)`.
- Conservation gain is `effort * (3 + count // 2) + (2 if distance <= 20 else 0)`;
  it costs 1 energy and 2 supplies per effort point, plus 1 day.
- Query ordering uses the requested key, then ascending id as the deterministic tie-break.
  Leaderboard defaults to value descending.

## Errors
Every invalid command prints one `ERR <CODE>` line and processing continues with exit code 0.
Codes: SYNTAX, UNKNOWN_COMMAND, BAD_ARG, BAD_VALUE, NO_INIT, DUPLICATE, NOT_FOUND,
INSUFFICIENT, EXHAUSTED, EMPTY.
