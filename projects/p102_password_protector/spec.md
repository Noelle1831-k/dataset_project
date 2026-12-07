# Password Protector CLI Specification

The engine reads whitespace-separated commands from standard input, one per line. Blank lines are ignored. `EOF` or a line containing only `QUIT` exits with status 0. Invalid commands print one `ERR <CODE>` line and processing continues. All output is deterministic and uses ASCII.

## Data model

An account has a positive integer id, a service token, a username token, and a password token. Tokens are 1-64 visible ASCII characters without whitespace. A password strength score in `0..100` is computed exactly from length, distinct characters, character classes, and repetition:

- length points: `4*n` for `n <= 12`, else `48 + 2*(n-12)`
- distinct points: `2*min(distinct, 16)`
- class points: `6` for each of lowercase, uppercase, digit, symbol
- repetition penalty: `3*(n-distinct)`
- score is the sum clamped to `0..100`

An account is weak when score `< 50` and reused when another account has the same password. Flags are `W`, `R`, both (`WR`), or `-`. Passwords are never printed; masks are a fixed run of eight stars.

## Commands

- `ADD <id> <service> <username> <password>` -> `OK ADD <id> <score>`
- `UPDATE <id> <field> <value>` where field is `service`, `user`, or `password` -> `OK UPDATE <id> <score>`
- `DEL <id>` -> `OK DEL <id>`
- `SHOW <id>` -> `ACCOUNT <id> <service> <username> ******** <score> <flags>`
- `LIST` / `LIST <minScore>` / `LIST <minScore> <servicePrefix>` -> first `LIST <count>`, then one `ITEM <id> <service> <username> <score> <flags>` per account in ascending id order
- `RANK <k>` -> first `RANK <count>`, then `RANKED <position> <id> <service> <score>` ordered by score descending, then id ascending, at most k rows
- `STATS` -> `STATS <total> <avg> <median> <max> <min> <weak> <reused> <unique>`
- `UNDO` / `UNDO <n>` -> `OK UNDO <applied>`; n defaults to 1 and is capped by available history

`avg` is `sum(scores) // total`; `median` is the middle score or the floor of the two middle scores; `reused` counts accounts sharing a password with at least one other account; `unique` counts distinct passwords. Empty statistics are all zero. Undo restores the vault to the state before the last mutation and never undoes itself.

## Errors

`ERR SYNTAX`, `ERR ARG`, `ERR DUP_ID`, `ERR NOT_FOUND`, `ERR FIELD`, `ERR NO_HISTORY`, `ERR UNKNOWN`. Every error leaves state unchanged and the process still exits 0.
