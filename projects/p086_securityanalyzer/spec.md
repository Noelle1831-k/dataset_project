# SecurityAnalyzer — line protocol specification

Reads UTF-8 lines from stdin until EOF or `QUIT`. Blank/whitespace-only lines are
ignored. Tokens are separated by spaces/tabs. Every command writes exactly one
result block and the process exit code is always 0 (invalid input prints `ERR`).

## State

- Asset: `(aid, name, tier)`; `tier` in `1..5`, ids/names are printable ASCII
  tokens of length `1..32`.
- Finding: `(vid, aid, severity, score_bp, patched)`; `severity` in `1..4`,
  `score_bp` in `0..10000` (CVSS basis points), `patched` in `{0,1}`. A finding
  always starts unpatched.
- Asset risk score: `sum(severity * score_bp * tier for unpatched findings of
  the asset) // 1000` using non-negative floor division.
- Undo history: inverse operations for `ASSET`, `VULN`, `PATCH` are kept LIFO.

## Commands

| Command | Success output | Errors |
|---|---|---|
| `ASSET <aid> <name> <tier>` | `OK ASSET <aid>` | `ERR SYNTAX`, `ERR ARG`, `ERR EXISTS` |
| `VULN <vid> <aid> <severity> <score_bp>` | `OK VULN <vid>` | `ERR SYNTAX`, `ERR ARG`, `ERR EXISTS`, `ERR NOT_FOUND` |
| `PATCH <vid>` | `OK PATCH <vid>` | `ERR SYNTAX`, `ERR NOT_FOUND`, `ERR ALREADY_PATCHED` |
| `UNDO` | `OK UNDO <KIND> <id>` | `ERR SYNTAX`, `ERR NOHIST` |
| `LIST <min_sev>` | `VULN <vid> <aid> <sev> <bp> <patched>` lines + `END <count>` | `ERR SYNTAX`, `ERR ARG` |
| `RANK <k>` | `RANK <pos> <aid> <score>` lines + `END <n>` | `ERR SYNTAX`, `ERR ARG` |
| `AUDIT` | `AUDIT assets=<n> vulns=<n> unpatched=<n> patched=<n> total_risk=<n> mean_risk=<n> median_risk=<n> critical=<n>` | `ERR SYNTAX` |
| `QUIT` | none, exit 0 | — |

- `LIST` prints every finding with `severity >= min_sev` (0 permitted), sorted by
  `vid` ascending (byte order).
- `RANK` prints at most `k` assets ordered by risk score descending, ties by
  `aid` ascending. `k` must be a positive integer; it is clamped to the asset
  count.
- `AUDIT`: `mean_risk = total_risk // assets` (0 when no assets); `median_risk`
  is the lower median of the per-asset risk scores (0 when no assets);
  `critical` counts unpatched findings with `severity == 4`.
- `UNDO` reverts the most recent state change: removes the asset, removes the
  finding, or clears the patched flag. Output names the reverted kind and id.

Unknown commands and arity problems print `ERR SYNTAX`; malformed or
out-of-range numbers print `ERR ARG`.
