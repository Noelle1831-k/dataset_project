# Rhythm Dance Studio — CLI contract (cohort model_b)

Pure stdin -> stdout. One response line per accepted command. Blank lines are
ignored. `EXIT`/`QUIT` terminate with status 0; EOF also exits 0. Every invalid
input prints a single `ERR <CODE>` line and processing continues.

## Commands
REGISTER <id> <style> <level> <fee>
UPDATE <id> <field> <value>
REMOVE <id>
ROLLBACK <steps>
FILTER <style|*> <min_level> <max_fee>
LEADERBOARD <k>
REPORT
EXIT | QUIT

## Field domains
id: 1..16 chars from [A-Za-z0-9_];  style: JAZZ HIPHOP BALLET SALSA TAP
level 1..5; fee 0..1000000 cents; enrolled 0..10000; rating 0..10000 basis points
UPDATE fields (case-insensitive): LEVEL, FEE, ENROLLED, RATING
At most 200 registered classes. The journal retains the last 256 snapshots.

## Derived integers
score = ((enrolled * 100 + rating) * level) / 100      (floor, operands >= 0)
status = HOT       when enrolled >= 20 and rating >= 8000
         STEADY    when rating >= 6000
         COLD      otherwise

## Response lines
REGISTER -> OK REGISTER id=<id> score=<s> status=<st>       (+ ALERT id=<id> status=HOT)
UPDATE   -> OK UPDATE id=<id> field=<FIELD> value=<v> score=<s> status=<st>  (+ ALERT)
REMOVE   -> OK REMOVE id=<id> remaining=<n>
ROLLBACK -> OK ROLLBACK steps=<n> remaining=<n>
FILTER   -> OK FILTER count=<n> then n lines
            CLASS id=<id> style=<st> level=<l> fee=<f> enrolled=<e> rating=<r> score=<s> status=<x>
LEADERBOARD -> OK LEADERBOARD count=<n> then n lines RANK pos=<i> id=<id> score=<s>
REPORT   -> OK REPORT n=<n> enrolled=<e> mean_fee=<m> median_fee=<md> p95_fee=<p> outliers=<o> score_total=<t> hot=<h>

Errors: UNKNOWN_CMD SYNTAX ARG_TYPE ARG_RANGE DUP_ID NOT_FOUND BAD_FIELD
        NO_HISTORY CAPACITY

## Determinism rules
Filter/leaderboard order: score desc, then enrolled desc, then id ascending (ASCII).
median_fee = sorted_fees[(n-1)//2]                 (lower median)
p95_fee    = sorted_fees[(95*n + 99)//100 - 1]     (nearest rank)
mean_fee   = total_fee // n ;  outlier when fee > 2 * mean_fee
ROLLBACK n undoes the last n mutations (n == depth restores the empty studio);
n < 1 -> ERR ARG_RANGE ; n > history depth -> ERR NO_HISTORY.
