# Storytime Fun (Model B)

Headless stdin/stdout storybook authoring service. Every mutation is journaled as a full
story snapshot. Integers are exact; ratings are stored as star totals and report scores are
integer basis points (0..50000). Exit code is 0 for success and every domain/syntax error.

## Commands
- REGISTER id= title= theme= pages= min_age= max_age=
  themes: castle,fable,forest,ocean,space. Initial status draft, ratings 0/0.
- UPDATE id= field= value=   fields: title,theme,pages,min_age,max_age,status
- REMOVE id=
- RATE id= stars=           stars 1..5, cumulative
- ROLLBACK n=               undo the latest n successful mutations
- FILTER [theme=] [min_pages=] [max_pages=] [age=] [status=]  sorted by id
- LEADERBOARD [limit=]      rated stories only; score desc, ratings desc, pages desc, id asc
- REPORT                    active totals, page median/p90, mean rating bp, top theme
- INSPECT id=
- EXIT / EOF                prints BYE, exits 0
Blank lines ignored. Unknown command/key or malformed key=value -> ERR SYNTAX.
Invalid bounds/types -> ERR BAD_ARG. Missing entity -> ERR NOT_FOUND.
Duplicate id -> ERR CONFLICT. Rollback beyond history -> ERR EMPTY.
