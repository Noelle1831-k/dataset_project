# SecurityShield — IoT Threat Monitor (line protocol)

Reads commands from stdin, one per line, writes one or more lines to stdout.
Blank lines are ignored. `QUIT` or EOF terminates with exit code 0. Every
invalid command prints `ERR <CODE>` and execution continues.

## State

- Devices: `id` (ident, <=31 chars), `name` (ident), `cls` in
  `cam|sensor|gateway|hub|lock`, `crit` in 1..5.
- Vulnerabilities: `vid` ident, owning device, `sev` 1..5, `cvss` in 0..10000
  (basis points of the 0..10 CVSS range), `patched` flag.
- Access attempts: device + verdict in `ALLOW|DENY|BLOCK`.
- Patch budget: starts at 500 units; a patch costs `sev * 10`.
- Caps: 256 devices, 512 vulns, 1024 attempts, 1024 undo entries.

## Risk score (exact integers)

```
score = BASE[cls] + crit * 30
      + sum(sev * 20 + cvss // 100       for open vulns)
      + 5 * (number of patched vulns)
      + 15 * (number of BLOCK attempts)
      + 5 * (number of DENY attempts)
```
`BASE = cam:40, sensor:20, gateway:60, hub:30, lock:50`. Scores are never
negative and never rounded.

## Commands

| Command | Success output | Notes |
|---|---|---|
| `DEV id name cls crit` | `OK DEV <id>` | `ERR DUP_ID`, `ERR CLASS`, `ERR ARGS`, `ERR LIMIT` |
| `VULN dev vid sev cvss` | `OK VULN <vid> open=<n> cost=<c>` | `ERR NO_DEVICE`, `ERR DUP_ID`, `ERR ARGS`, `ERR LIMIT` |
| `PATCH vid` | `OK PATCH <vid> left=<budget>` | `ERR NO_VULN`, `ERR ALREADY`, `ERR BUDGET` |
| `ACCESS dev verdict` | `OK ACCESS <dev> <verdict>` | `ERR NO_DEVICE`, `ERR VERDICT`, `ERR ARGS`, `ERR LIMIT` |
| `SCAN dev` | `SCAN <id> <score> <open> <patched> <blocked>` | `ERR NO_DEVICE` |
| `RANK k` | `RANK <n>` then `<id> <score>` lines | `ERR RANGE`; k clamped to device count |
| `LIST ALL` / `LIST cls` | `LIST <n>` then `<id> <cls> <crit> <score> <open>` lines, id ascending | `ERR CLASS` |
| `STATS` | `STATS dev= .. vuln= .. open= .. patched= .. blocked= .. total= .. mean= .. median= .. top= ..` | mean is floor(total/dev), median is the lower median, `top=-` when empty |
| `UNDO` | `OK UNDO <KIND>` | rolls back the last DEV/VULN/PATCH/ACCESS, `ERR EMPTY_UNDO` |

Ranking order: score descending, then device id ascending. `RANK 0` prints
only the header line. `STATS` prints `-` for `top` when no device exists; the
mean and median are `0` in that case.
