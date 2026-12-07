# Culture Expressions (Model-B)

Line protocol over stdin/stdout. Commands use `key=value` tokens.

- `REGISTER id= kind= region= duration= score= [title=]` creates an active expression. Kinds: art, music, dance, story. Duration 1..600, score 0..10000, maximum 300 records.
- `UPDATE id= [score=] [duration=] [status=]` mutates at least one field; status is active or archived.
- `REMOVE id=` deletes an active or archived record.
- `ROLLBACK n=` restores the state before the last n successful mutations.
- `FILTER [kind=] [region=] [status=] [min_score=] [max_score=]` returns matching records sorted by descending score then ascending id.
- `LEADERBOARD [k=] [kind=] [region=]` returns the top k active records, default k=5, sorted score descending then id ascending.
- `REPORT` prints deterministic integer aggregate statistics.
- `EXIT` or `QUIT` ends the session.

Errors print `ERR <CODE>` and never terminate the process: SYNTAX, ARG, TYPE, RANGE, DUP, NOTFOUND, EMPTY, CMD, STATE. Successful output uses stable label=value tokens and integer arithmetic only.
