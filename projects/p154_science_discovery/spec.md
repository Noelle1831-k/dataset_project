# p154_science_discovery — Science Discovery Lab Engine

Pure stdin -> stdout line protocol. Blank lines ignored. `EOF` or `QUIT` exits 0.
All arithmetic is exact integer arithmetic. All errors print `ERR <CODE>` and exit code stays 0.

## Domain model

An **experiment** (EXP) is a lab project: id, field (string, no spaces), budget (int >= 0),
difficulty (int 1..10). A **trial** belongs to an experiment: trial id, exp id, cost (int >= 0),
yield score (int 0..10000 basis points). Experiments accumulate trials.

## Commands

1. `ADD_EXP <id> <field> <budget> <difficulty>`
   - Creates an experiment. id must be a positive integer, field a non-empty token of
     `[A-Za-z0-9_-]+`, budget >= 0, difficulty in 1..10.
   - Errors: `ERR DUP_ID`, `ERR BAD_ARG`, `ERR RANGE`, `ERR CAPACITY` (max 256 experiments).
   - Output: `OK EXP <id>`

2. `ADD_TRIAL <exp_id> <trial_id> <cost> <yield>`
   - Attaches a trial. trial_id positive int, unique globally. cost >= 0, yield in 0..10000.
   - Rejects when cost would exceed the experiment budget: `ERR OVER_BUDGET`.
   - Errors: `ERR NO_EXP`, `ERR DUP_ID`, `ERR BAD_ARG`, `ERR RANGE`, `ERR CAPACITY` (max 4096 trials).
   - Output: `OK TRIAL <trial_id> EXP <exp_id> REMAIN <budget-cost>`

3. `SET_STATE <exp_id> <STATE>`
   - STATE in {`OPEN`,`LOCKED`,`ARCHIVED`}. Transition rules:
     - OPEN -> LOCKED allowed; LOCKED -> OPEN allowed; LOCKED -> ARCHIVED allowed.
     - OPEN -> ARCHIVED rejected `ERR STATE` (must lock first).
     - same-state set is a no-op but still `OK`.
     - no trials may be added to a non-OPEN experiment: `ERR STATE`.
   - Output: `OK STATE <exp_id> <STATE>`

4. `UNDO <n>`
   - Reverts the last `n` state-mutating actions (ADD_EXP, ADD_TRIAL, SET_STATE).
   - n positive int, capped at history depth; `UNDO` with empty history prints `OK UNDO 0`.
   - Errors: `ERR BAD_ARG`, `ERR RANGE` (n <= 0).
   - Output: `OK UNDO <actually_undo>`

5. `LIST_EXP [<field>]`
   - With no field: lists all experiments sorted by id ascending.
   - With a field: lists only that field, sorted by id ascending.
   - Line: `EXP <id> <field> <budget> <spent> <difficulty> <STATE> <trials>`
   - Terminated by `END <count>`.

6. `TOP_EXP <k>`
   - Ranks experiments deterministically: primary = total yield sum (desc),
     secondary = trials count (desc), tertiary = id (asc). k positive int.
   - Only experiments with at least one trial are ranked. k capped at eligible count.
   - Line: `RANK <pos> <id> <yield_sum> <trials>`
   - Terminated by `END <emitted>`.
   - Errors: `ERR BAD_ARG`, `ERR RANGE`.

7. `STATS`
   - `STATS TOTAL <experiments> <trials> <yield_sum> <spent> <budget>`
   - `STATS AVG <avg_yield_per_trial>` — floor division, 0 when no trials.
   - `STATS MEDIAN <median_trial_yield>` — lower median (sorted[n/2] for even count is
     index n//2 over ascending order; for even counts use element at (n-1)//2 -> lower median).
   - `STATS OUTLIERS <low_count> <high_count>` where a trial is low if yield < 2500 and
     high if yield > 7500.
   - `STATS FIELDS <distinct_fields>`
   - `STATS TOPFIELD <field> <yield_sum>` — field with greatest yield sum, ties -> lexicographically smallest field; `NONE` when no trials.

8. `RESET` — clears all experiments, trials and history. `OK RESET`

## Determinism / parity notes
- No floating point anywhere. Averages use integer floor division on non-negative sums.
- Median uses lower-median indexing `(n-1)//2`.
- String field ordering is byte-wise lexicographic (identical across languages).
- Capacity: 256 experiments, 4096 trials.
- History holds up to 8192 actions; older actions dropped from the bottom (FIFO trim).
