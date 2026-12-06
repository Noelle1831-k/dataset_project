# Storytime Fun — line protocol spec

Each line is a command; blank lines are ignored; EOF or QUIT exit 0.
All numbers are integers. Errors print `ERR <CODE>` and continue.

## Commands
- `CREATE <story> <title> <age_min> <age_max>` -> `OK CREATE <story>`
- `ADD <story> <scene> <theme> <character> <words>` -> `OK ADD <story> <scene>`
- `EDIT <story> <scene> <words>` -> `OK EDIT <story> <scene> <words>`
- `QUIZ <story> <scene> <qcount> <difficulty>` -> `OK QUIZ <story> <scene> <qcount> <difficulty>`
- `REMOVE <story> <scene>` -> `OK REMOVE <story> <scene>`
- `PLAY <story>` -> `PLAY <story> <readiness> <words_total> <scenes> <quiz_points>`
- `RANK <k>` -> `RANK <count>` + `R <story> <readiness> <words>` lines + `END`
- `STATS <story>` -> `STATS <story> <scenes> <total> <mean> <median> <min> <max> <quiz> <readiness>`
- `FIND <theme> <min_words>` -> `FIND <count>` + `F <story> <scene> <words>` lines + `END`
- `UNDO` -> `UNDO <depth>`

## Validation
- story id: 1..12 chars, starts a-z, then a-z/0-9/_ ; title 1..24 chars of a-z/0-9/_/-
- 0 <= age_min <= age_max <= 12 ; max 12 scenes per story
- theme: forest ocean space castle city ; character: fox bear robot fairy dragon
- words 1..5000 ; qcount 1..10 ; difficulty 1..5 ; quiz requires words >= 100
- k 1..10 ; min_words 0..5000
- ERR CMD unknown, ERR ARG bad token/count, ERR DUP existing id, ERR NOENT missing, ERR CAP scene limit, ERR RULE domain rule, ERR EMPTY empty undo stack

## Readiness (0..100)
`words//20 + 2*sum(theme_w) + 3*sum(char_w) + 2*sum(qcount*difficulty) + 2*(age_max-age_min)`, clamped to 100.
theme_w: forest 3, ocean 4, space 5, castle 6, city 2. char_w: fox 2, bear 3, robot 4, fairy 5, dragon 6.
Ties in RANK: readiness desc, words desc, story id asc.
FIND order: words desc, story asc, scene asc.
