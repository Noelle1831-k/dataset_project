# Drift Legends — CLI Engine Spec

Deterministic stdin -> stdout drift competition simulator. One command per line, blank lines
ignored, `QUIT` or EOF exits with code 0. Every error prints `ERR <CODE>` and keeps the
process alive (exit code stays 0).

## Static tables

Cars `car` = (grip, power, mass):

| id | grip | power | mass |
| --- | --- | --- | --- |
| ae86 | 620 | 130 | 940 |
| rx7 | 700 | 280 | 1180 |
| silvia | 660 | 205 | 1060 |
| supra | 640 | 320 | 1420 |

Tracks `track` = (grip_bonus, corners) where each corner is (ideal_angle, tightness):

| id | bonus | corners |
| --- | --- | --- |
| coastline | 0 | (42,3) (55,5) (38,2) (62,6) (48,4) |
| harbor | 120 | (35,2) (50,4) (68,7) (44,3) |
| canyon | 60 | (58,6) (40,3) (70,8) (36,2) (52,5) (46,4) |
| nightfall | 200 | (64,7) (30,2) (54,5) (72,9) (41,3) |

## State

Active session: car id, track id, fuel capacity, fuel left, setup (grip_bp, power_bp,
weight_bp) all default 10000, `score`, `combo`, `max_combo`, `drift_count`,
`corner_index` (0-based, advances modulo corner count), and an undo snapshot stack
(capacity 48, oldest dropped on overflow). Archived runs: `run_id` (1-based increasing),
car, track, score, drifts, max_combo.

## Commands

* `INIT <car> <track> <fuel>` -> `INIT <car> <track> fuel=<fuel>`
  fuel must be 40..200, ids must exist. Fails with `ERR SESSION_ACTIVE` if a session is open.
  Errors: `ERR ARG_COUNT`, `ERR ARG_TYPE`, `ERR UNKNOWN_CAR`, `ERR UNKNOWN_TRACK`,
  `ERR FUEL_RANGE`.
* `SETUP <grip_bp> <power_bp> <weight_bp>` -> `SETUP grip=<g> power=<p> weight=<w>`
  each basis point value must be 5000..15000. Pushes an undo snapshot of kind `setup`.
  Errors: `ERR NO_SESSION`, `ERR ARG_COUNT`, `ERR ARG_TYPE`, `ERR BP_RANGE`.
* `DRIFT <angle> <speed> <ticks>` -> `DRIFT score=<gain> total=<score> combo=<c> fuel=<f> corner=<i>`
  angle 15..75, speed 40..220, ticks 1..20. Fuel cost
  `ticks * (1 + speed / 100) + eff_weight / 400`; if it exceeds fuel left the command
  fails with `ERR NO_FUEL` and changes nothing.
  Errors: `ERR NO_SESSION`, `ERR ARG_COUNT`, `ERR ARG_TYPE`, `ERR ANGLE_RANGE`,
  `ERR SPEED_RANGE`, `ERR TICKS_RANGE`, `ERR NO_FUEL`.
* `UNDO` -> `UNDO <kind> score=<s> combo=<c> fuel=<f>` restoring the last snapshot
  (`kind` is `drift` or `setup`). Errors: `ERR NO_SESSION`, `ERR NO_HISTORY`.
* `FINISH` -> `FINISH run=<id> score=<s> drifts=<n> combo=<m>` archives the session
  (needs >= 1 drift) and closes it. Errors: `ERR NO_SESSION`, `ERR EMPTY_RUN`.
* `DROP <run_id>` -> `DROP run=<id> score=<s>` removes an archived run.
  Errors: `ERR ARG_COUNT`, `ERR ARG_TYPE`, `ERR UNKNOWN_RUN`.
* `STATE` -> `STATE car=<c> track=<t> corner=<i>/<n> score=<s> combo=<c> max=<m>
  fuel=<f>/<cap> drifts=<d>` or `STATE none`.
* `RANK <k> [car]` -> first line `RANK <shown>`, then one line per entry
  `<rank> <run_id> <score> <car> <track>`. Order: score descending, then run_id ascending.
  `k` must be 1..1000; unknown car id is `ERR UNKNOWN_CAR`. Errors: `ERR ARG_COUNT`,
  `ERR ARG_TYPE`, `ERR K_RANGE`.
* `STATS` -> `STATS runs=<n> total=<t> mean=<m> median=<md> max=<mx> min=<mn>
  top_combo=<c> cars=<dc> tracks=<dt>` (integer floor mean; integer median, lower
  middle for even counts averaged with floor).
* `QUIT` -> no output, exit 0.

## Integer scoring model (exact, all divisions on non-negative integers)

```
effective_grip = car.grip * grip_bp / 10000 + track.grip_bonus
grip_scale     = 200 + effective_grip / 4
eff_power      = car.power * power_bp / 10000
eff_weight     = car.mass * weight_bp / 10000
style_bp       = 10000 + (eff_power * 10000) / (eff_weight + 200)
angle_delta    = abs(angle - corner.ideal_angle)
ideal_speed    = 60 + corner.tightness * 12
speed_delta    = abs(speed - ideal_speed)
line_bonus     = angle_delta <= 4 ? 250 : (angle_delta <= 10 ? 120 : 20)
combo          = line_bonus >= 120 ? combo + 1 : 0     (then used below)
raw            = (angle * speed) / 10
unit           = raw * grip_scale / 100
zoom           = unit * style_bp / 10000
per_tick       = zoom * ticks
combo_bp       = 10000 + min(combo, 10) * 250
gain           = per_tick * combo_bp / 10000
penalty        = speed_delta <= 20 ? 0 : (speed_delta - 20) * ticks * 3
gain           = max(0, gain - penalty)
```

`max_combo` updates after the combo transition; `corner_index` advances by one (wrapping).
Fuel is deducted and the gain added to `score`.
