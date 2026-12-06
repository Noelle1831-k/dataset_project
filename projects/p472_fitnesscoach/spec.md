# FitnessCoach CLI specification

Line protocol on stdin, one command per line, blank lines ignored. `QUIT` or EOF exits 0.
Every failure prints a single `ERR <CODE>` line and the process keeps running.

## Vocabulary
- muscle: `chest back legs arms core cardio`
- equipment: `none dumbbell barbell machine band`
- goal: `strength endurance weightloss`

## Commands
1. `EX <id> <name> <muscle> <equip> <duration> <intensity> <cal_per_min>`
   Adds an exercise. duration 1..240, intensity 1..5, cal_per_min 1..100.
   Duplicate id -> `ERR DUP`; malformed -> `ERR ARG`. Success: `OK EX <id>`.
2. `USR <uid> <goal> <level> <equip_csv|-> <max_duration>`
   Upsert a profile. level 1..3, max_duration 10..600. Existing profiles keep
   their logged sessions and totals. Success: `OK USR <uid>`.
3. `PLAN <uid> <limit>` (limit 1..12)
   Eligible exercises: equipment owned or `none`, and intensity <= level + 1.
   Picks round-robin over muscle groups in fixed order; inside a group the best
   remaining exercise wins by intensity desc, calories desc, id asc. A pick is
   taken only when it still fits the profile's max_duration and the item limit.
   Output `PLAN <uid> <count> <total_min> <total_cal>` then one line per pick:
   `ITEM <index> <ex_id> <muscle> <minutes> <calories>` where calories = minutes * cal_per_min.
   No eligible exercise -> `ERR EMPTY`; unknown user -> `ERR NOUSER`.
4. `LOG <uid> <ex_id> <minutes>` (minutes 1..exercise duration)
   Records a session, calories = minutes * cal_per_min, updates user totals.
   Output `OK LOG <uid> <ex_id> <minutes> <calories> <sessions>`.
5. `DEL <ex_id>` removes an exercise; `OK DEL <id>`; unknown -> `ERR NOEX`.
6. `UNDO` reverts the last mutation (EX add, DEL, USR profile upsert, LOG).
   Output `OK UNDO <kind> <key>` with kind in `EX DEL USR LOG`; empty -> `ERR EMPTY`.
7. `FIND <muscle|*> <equip|*> <min_intensity>` filters the library, sorted by
   intensity desc, calories desc, id asc. Output `FIND <n>` then
   `EX <id> <name> <muscle> <equip> <duration> <intensity> <cal>` per row.
8. `STAT <uid>` prints `STAT <uid> <sessions> <total_min> <total_cal> <avg_cal> <top_muscle> <distinct>`
   with avg_cal = total_cal // sessions (0 when empty, top muscle `-`), followed by
   `MUSCLE <muscle> <minutes> <calories>` lines sorted by calories desc, muscle asc.
   Unknown user -> `ERR NOUSER`.

Unknown command -> `ERR CMD`. All arithmetic is integer; no floating point.
