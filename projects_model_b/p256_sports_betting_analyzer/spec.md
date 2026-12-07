# Sports Betting Analyzer (Model B)

Pure stdin/stdout deterministic engine. Commands are `KEY=value` tokens after the
verb; blank lines are ignored. Every invalid request prints `ERR CODE` and exits
0. Numeric values are exact integers: ratings 0..100, decimal odds x100 in
101..1000, probabilities in basis points. Model probabilities use
`h=5000+(hr-ar)*35`, `d=2600-abs(hr-ar)*10`, `a=remainder`, clamped to
800..7200 and normalised to 10000. Implied probability is `1000000/odds`
(integer floor). Edge is model probability minus implied probability.

Commands: REGISTER, UPDATE, REMOVE, EVAL, QUERY (`mode=filter|board|report`),
ROLLBACK, EXIT. Mutations are journaled as full registry snapshots. Error codes:
SYNTAX, BAD_ARG, BOUNDS, DUPLICATE, NOT_FOUND, EMPTY, CONFLICT, LIMIT.
