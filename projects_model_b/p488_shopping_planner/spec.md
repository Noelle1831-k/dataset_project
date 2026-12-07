# Shopping Planner (Model B)

stdin -> stdout, one command per line. Blank lines ignored. EOF or EXIT/QUIT returns 0.
Items: id, name, cat, qty (1..999), cents (0..99999 unit price), priority (0..100).
Lines that are invalid print a single `ERR <CODE>` line and do not change state.

- ADD id=... name=... cat=... qty=... cents=... priority=...
  -> `OK ADD id=<id> size=<n>`
- UPDATE id=... [qty=...] [cents=...] [priority=...] (at least one field)
  -> `OK UPDATE id=<id> size=<n>`
- REMOVE id=...
  -> `OK REMOVE id=<id> size=<n>`
- PLAN budget=...
  -> `PLAN count=<n> spend=<total> value=<total> ids=<a,b|->`
  Candidate value=qty*priority, spend=qty*cents. Rank by efficiency
  floor(value*10000/(spend+1)) desc, value desc, id asc; greedily take fitting items.
- FILTER [cat=...] [minp=...] [maxp=...]
  -> `FILTER count=<n> spend=<s> value=<v>` then `ITEM ...` rows sorted
  priority desc, id asc.
- REPORT
  -> `REPORT items=<n> qty=<n> spend=<n> value=<n> avgp=<n> medp=<n> top=<ids|->`
  medp is the lower median priority.
- ROLLBACK [steps=...] (default 1, range 1..32)
  -> `ROLLBACK steps=<applied> size=<remaining_history>`
  Restores the oldest snapshot in the rolled-back suffix; ERR EMPTY when no history.

Error codes: SYNTAX, ARG, DUP, NOT_FOUND, EMPTY, COMMAND.
