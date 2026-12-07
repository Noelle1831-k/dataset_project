# Data Profiler

Line protocol over stdin. Blank lines ignored; `QUIT` or EOF exits 0.
Records have an integer id (1..100000), name token, integer score (0..1000) or `_`, and city token.
`CREATE id name score city`, `UPDATE id field value` (field: name|score|city), `DELETE id`,
`UNDO`, `QUERY field op value`, `RANK k`, `PROFILE`. Tokens are whitespace separated.
Missing values are `_`. QUERY supports `= != < <= > >=` for score and `= != ~` for text.
Output is deterministic; invalid input prints `ERR CODE` without terminating.
