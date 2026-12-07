# Air Combat Squadron — Model B CLI

Pure stdin/stdout. Blank lines ignored; EOF, `EXIT`, and `QUIT` exit 0. Invalid input prints `ERR <CODE>` and never changes state.

## Commands

- `DEPLOY id role hp fuel ammo` — add an aircraft. `id` is 1..8 chars of A-Z/0-9/_/- (canonical uppercase). Roles: FIGHTER, INTERCEPTOR, BOMBER. Bounds: hp 1..120, fuel 0..100, ammo 0..40. Duplicate id -> `ERR DUP`.
- `ENGAGE id threat` — sortie against threat 1..5. Consumes `threat` fuel and 2 ammo. Adds score `role_base + 25*threat + 2*(hp_after//10)`, where role bases are 100/90/70. Damage is `max(1, 4*threat - defense)` with defenses 2/3/1. hp<=0 -> DOWN. hp<=30 -> DAMAGED; otherwise ACTIVE. Insufficient fuel/ammo -> `ERR FUEL` / `ERR AMMO`.
- `SUPPLY id fuel ammo` — add fuel 0..100 and ammo 0..40, capped at 100/40. A downed aircraft cannot be supplied.
- `FILTER [role=R] [status=S] [min_score=N]` — at least one distinct key; rows are ordered by id.
- `LEADERBOARD k` — k 1..10; score descending, then id ascending.
- `ROLLBACK n` — n 1..32; undo the last n successful state-changing commands. Snapshots are retained across rollback and removed when used.
- `REPORT` — integer units/status totals, mean, median, nearest-rank p90, sorties, operations and top score holder.

All arithmetic is integer and deterministic. Error codes: SYNTAX, ARG, NOT_FOUND, DUP, FUEL, AMMO, DOWN, ROLLBACK, UNKNOWN.
