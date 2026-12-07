# p326 Office Vacation Request Manager

Line protocol engine. Each line is one command; blank lines are ignored;
`QUIT` or `EOF` stops the stream with exit code 0. Errors print `ERR <CODE>`
on stdout and never abort the run.

## Ledger
Each employee gets an allowance (default 30 days, `SETLIMIT` 1..60) and an
approved-day usage counter. Approved requests consume the counter; deleting,
rejecting or undoing an approval refunds it.

## Commands
| Command | Reply |
| --- | --- |
| `ADD emp days start kind priority` | `OK ADD <id> PENDING` |
| `UPDATE id days start kind priority` | `OK UPDATE <id>` (pending only) |
| `DEL id` | `OK DEL <id>` |
| `GET id` | `REQ id emp days start kind status priority` |
| `LIST [status] [kind]` | `LIST <n>` + `REQ ...` ascending id |
| `APPROVE id` | `OK APPROVE <id> <used>` |
| `REJECT id` | `OK REJECT <id>` |
| `STATUS id` | `STATUS id status emp used available` |
| `BALANCE emp` | `BALANCE emp limit used available` |
| `SETLIMIT emp limit` | `OK LIMIT emp limit` |
| `TOP n [kind]` | `TOP <m>` + `RANK pos emp days count` |
| `STATS` | `STATS total pending approved rejected used avg median top_kind employees urgent` |
| `WINDOW a b` | `WINDOW a b hits covered peak` |
| `HISTORY` | `HISTORY <n>` + `H <seq> action id` |
| `UNDO` | `OK UNDO action id` or `ERR EMPTY` |

`days` 1..60, `start` 1..365 with `start+days-1 <= 365`, `kind` in
`ANNUAL|SICK|UNPAID`, `priority` 1..9. Approval requires remaining allowance
and no interval overlap with another approved request of the same employee.
Ranking keys: approved days desc, approved count desc, priority sum desc, name asc.
