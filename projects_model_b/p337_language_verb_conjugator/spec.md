# Language Verb Conjugator (Model B)

A deterministic `stdin -> stdout` line protocol for a small Spanish/French verb
registry. Blank lines are ignored. Every line is one command. Invalid input
returns one `ERR <CODE>` line and the process keeps running with exit status 0.

## Commands

- `REGISTER id=V1 verb=hablar lang=es group=ar stem=habl irregular=0`
- `CONJUGATE id=V1 tense=PRESENT person=2`
- `UPDATE id=V1 field=stem value=habl`
- `REMOVE id=V1`
- `SEARCH mode=filter [lang=es] [group=ar] [irregular=0] [min_score=0]`
- `SEARCH mode=rank k=3 [lang=es] [group=ar]`
- `SEARCH mode=view id=V1 [tense=PRESENT]`
- `ROLLBACK`
- `REPORT`
- `EXIT` or `QUIT` or EOF

## Rules

`id` is 1-12 ASCII alphanumerics. `verb` and `stem` are 2-20 / 1-20 lowercase
letters. `lang` is `es` or `fr`; valid groups are `es: ar|er|ir` and
`fr: er|ir|re`. `irregular` is 0 or 1. `tense` is PRESENT or PAST and `person`
is 1..6. `k` is 1..50 and `min_score` is 0..100000.

Conjugation appends a tense/group/person suffix to the stem. A drill adds
`120 - 15 * |person - 3| + (20 if irregular else 0)` points. Mastery is `new`
below 200, `learning` below 400, and `mastered` at or above 400.

Every successful state mutation (REGISTER, UPDATE, REMOVE, CONJUGATE) stores a
snapshot. ROLLBACK restores the newest snapshot and cannot undo itself. Filter
search sorts IDs lexicographically. Rank search sorts by score descending then
ID ascending. REPORT uses integer floor arithmetic: mean score, lower median
and nearest-rank p90 (index `((n-1)*90)/100`).

## Canonical output

`OK REGISTER id=V1`, `OK UPDATE id=V1`, `OK REMOVE id=V1`,
`OK CONJ id=V1 form=hablo score=135 mastery=new`,
`OK FILTER n=2 ids=V1,V2`, `OK RANK n=3 ids=V2,V1,V4`,
`OK ROLLBACK seq=7 action=REGISTER`, `OK REPORT count=3 avg=135 median=120 p90=200 irregular=1 drills=4`,
plus `OK VIEW id=V1 verb=hablar lang=es group=ar mastery=new` followed by six
`FORM person=N tense=PRESENT value=...` lines.

Errors are `ERR SYNTAX`, `ERR ARG`, `ERR NOT_FOUND`, `ERR DUPLICATE`,
`ERR EMPTY`, or `ERR STATE`.
