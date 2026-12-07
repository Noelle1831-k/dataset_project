# Party Class Analyzer

Deterministic stdin -> stdout engine that analyzes RPG party class composition.
Every line is one command. Blank lines are ignored. `QUIT` or EOF exits `0`.
Invalid requests print `ERR <CODE>` and never change state.

## State

* `cap` party capacity (default 4, set by `INIT`)
* registered classes (max 64), each `id name role atk dfn util cost`
* selected party ids (max `cap`)
* undo stack (max 64 records)

Roles: `tank`, `healer`, `dps`, `support`, `control`.
Stats: `atk`, `dfn`, `util` in `0..100`; `cost` in `0..1000`.
Tokens (id <= 16 chars, name <= 24 chars) use ASCII letters, digits, `_`.

## Commands

* `INIT [cap]` - reset classes/party/history. cap `1..12` (default 4). `OK INIT cap=N`
* `ADDCLASS id name role atk dfn util cost` - register class. `OK ADD id=X`
* `UPDATE id atk dfn util cost` - rewrite stats (undoable). `OK UPDATE id=X`
* `PICK id` - add class to party. `OK PICK id=X size=N`
* `DROP id` - remove class from party. `OK DROP id=X size=N`
* `UNDO` - replay inverse of last PICK/DROP/UPDATE. `OK UNDO KIND id=X`
* `EVAL` - `EVAL score=S coverage=C/5 balance=B verdict=V`
* `QUERY role` - `QUERY role=R count=N` then `CLASS id name role atk dfn util cost score`
* `RANK k` - `RANK k=K count=N` then `POS pos id score`
* `STATS` - `STATS classes=N party=P cap=C mean_atk=A mean_def=D mean_util=U median_score=M top_role=R`

## Scoring

Class score = `atk*3 + dfn*2 + util*4 + role_bonus` where bonus is
tank 5, healer 7, dps 3, support 4, control 6.

EVAL: `total = sum(scores) + coverage*50 + balance/10 - missing_role_penalty`
with 40 penalty for each of `tank`/`healer` absent, balance = `max(0, 1000 - 5*spread)`
where spread is the largest minus smallest integer mean of atk/dfn/util.
Verdicts: `ELITE >= 2500`, `STRONG >= 1600`, `BALANCED >= 800`, `WEAK >= 300`, else `FRAGILE`.

Sorting is deterministic: score descending, then id ascending. Median uses the
lower middle element. `top_role` compares integer mean score per role, ties go to
the alphabetically smallest role name.

## Error codes

`SYNTAX`, `ARG`, `RANGE`, `ROLE`, `DUP`, `MISSING`, `FULL`, `UNDO`, `UNKNOWN`.
