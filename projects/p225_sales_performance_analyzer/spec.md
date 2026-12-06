# Sales Performance Analyzer — CLI Contract

Line protocol on stdin; one reply block per command; blank lines ignored; `QUIT` or EOF exits 0.
All money values are integer cents. Output is deterministic; tie-breaking is total desc, units desc, rep asc.

## Commands

- `ADD <id> <rep> <region> <amount> <units>` -> `OK ADD <id>`
  id in [1,999999], rep/region `[A-Za-z0-9_]{1,16}` / `{1,12}`, amount in [100,100000000], units in [1,1000000].
- `UPDATE <id> <amount> <units>` -> `OK UPDATE <id>`; unknown id -> `ERR NOENT`.
- `DEL <id>` -> `OK DEL <id>`; unknown id -> `ERR NOENT`.
- `UNDO` -> `OK UNDO <ADD|UPDATE|DEL> <id>`; nothing to undo -> `ERR EMPTY`.
- `GET <id>` -> `REC <id> <rep> <region> <amount> <units>`; unknown id -> `ERR NOENT`.
- `LIST` | `LIST <region>` | `LIST <region> <min> <max>` -> header `LIST <count>` then `REC ...` lines ascending by id.
- `RANK <k>` | `RANK <k> <region>` -> header `RANK <count>` then `POS <pos> <rep> <total> <units>` for the top reps.
- `STATS` | `STATS <region>` -> `STATS <count> total=<t> mean=<m> median=<md> max=<mx> min=<mn> units=<u> reps=<r>`

`mean` is integer floor(total/count); `median` is the lower median (sorted element at index (n-1)/2); empty stats print zeros.
Errors print `ERR SYNTAX`, `ERR ARG`, `ERR RANGE`, `ERR DUP`, `ERR NOENT`, `ERR EMPTY`, `ERR LIMIT`, all with exit code 0.
Capacity: 512 live records, 4096 retained undo actions.
