# Photo Framing Software — Model-B CLI Specification

## Purpose
A deterministic, symbolic framing catalogue. A frame profile records an identifier,
a decorative style, thickness, border width, and an optional finishing effect.
All output is canonical text on stdout; invalid input emits `ERR <CODE>` and exits 0.

## Entities
- `id`: 1..32 characters, ASCII letters/digits/underscore/hyphen.
- `style`: `classic`, `modern`, or `artistic`; bonuses 100, 200, 300.
- `width`: integer 1..2000 (frame thickness).
- `border`: integer 0..500 (mat width).
- `effect`: `none`, `shadow`, or `vignette`; bonuses 0, 50, 75.
- `score = width*2 + border*3 + style_bonus + effect_bonus` (exact integer).

## Commands
- `REGISTER <id> <style> <width> <border> <effect>` creates a profile.
- `UPDATE <id> <field>=<value> [...]` changes one or more fields.
- `REMOVE <id>` deletes a profile.
- `ROLLBACK <n>` restores the state preceding the last `n` successful mutations.
- `FILTER [clause ...]` lists profiles; clauses are `style=`, `effect=`,
  `min_width=`, `max_width=`, `min_score=`, `max_score=`, `sort=`, `limit=`.
  Default sort is score descending, width descending, then id ascending.
- `LEADERBOARD <k>` returns at most k profiles ordered by score descending,
  width descending, id ascending.
- `REPORT` or `REPORT ALL` prints aggregate statistics; `REPORT <id>` prints detail.
- `EXIT` or `QUIT` ends the stream. Blank lines are ignored.

## Output contracts
- `OK REGISTER <id> rev=<state-revision>`
- `OK UPDATE <id> rev=<state-revision>`
- `OK REMOVE <id> rev=<state-revision>`
- `OK ROLLBACK steps=<n> frames=<count> rev=<state-revision>`
- `FILTER count=<n>` followed by one row per frame.
- `LEADERBOARD count=<n>` followed by `<rank> <id> score=<s> width=<w>`.
- Summary report: `REPORT frames=<n> ... total_width=... total_border=...`.
- Detail report: `REPORT <id> style=... width=... border=... effect=... score=... rev=...`.

## Error codes
`ERR UNKNOWN_COMMAND`, `ERR SYNTAX`, `ERR ARG`, `ERR NOT_FOUND`, `ERR CONFLICT`,
`ERR ROLLBACK_RANGE`, `ERR EMPTY`. Processing continues after every error.

## Determinism
Pure integer arithmetic, fixed ordering, no clock, RNG, file I/O, or platform-specific
behavior. Median is the conventional integer midpoint for even populations; p90 uses
the nearest-rank index `ceil(0.9*n)-1`, computed with integer arithmetic.
