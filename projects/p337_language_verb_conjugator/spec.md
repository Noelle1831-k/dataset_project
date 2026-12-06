# Language Verb Conjugator — CLI Specification

stdin -> stdout line protocol. One command per line. Blank lines are ignored.
`QUIT` or EOF terminates with exit code 0. Every rejected command prints
`ERR <CODE>` on stdout and processing continues (exit code stays 0).

## Tokens

* `id`     : `[a-z][a-z0-9_]{0,15}` (1..16 chars, starts with a lowercase letter)
* `word`   : lowercase `a-z` only, 1..24 chars
* `inf`    : lowercase `a-z` only, 2..24 chars
* `lang`   : `es`, `fr`, `it`, `pt`
* `group`  : `ar`, `er`, `ir`, `irr`
* `tense`  : `pres`, `pret`, `fut`, `impf`, `subj`
* `person` : `1s`, `2s`, `3s`, `1p`, `2p`, `3p`
* `k`      : decimal integer 1..100 (no sign, no whitespace)

## Commands

| Command | Success output |
|---|---|
| `ADD <id> <lang> <inf> <group> <stem>` | `OK ADD <id>` |
| `SET <id> <key> <value>` (`key` in `stem`,`inf`,`group`) | `OK SET <id> <key>` |
| `OVR <id> <tense> <person> <form>` | `OK OVR <id> <tense> <person>` |
| `DEL <id>` | `OK DEL <id>` |
| `UNDO` | `OK UNDO <op> <id>` |
| `CONJ <id> <tense> <person>` | `FORM <id> <tense> <person> <form>` |
| `LIST <lang|*> <group|*> [<prefix>]` | `COUNT <n>` then `<id> <lang> <inf> <group> <stem>` |
| `RANK <tense> <person> <k>` | `RANKED <m>` then `<pos> <id> <score> <form>` |
| `STATS [<lang>]` | `VERBS <n>` / `LANGS <n>` / `GROUPS <ar> <er> <ir> <irr>` / `FORMS <n>` / `LEN <avg> <min> <max> <med>` |

`LIST` ordering: infinitive ascending, then id ascending.
`RANK` ordering: score descending, then form ascending, then id ascending.

## Conjugation engine (stem + suffix, exact string concatenation)

| tense | ar | er / ir / irr |
|---|---|---|
| pres | o as a amos ais an | o es e imos is en |
| pret | e aste o amos asteis aron | i iste io imos isteis ieron |
| fut  | infinitive + e as a emos eis an | same |
| impf | aba abas aba abamos abais aban | ia ias ia iamos iais ian |
| subj | e es e emos eis en | a as a amos ais an |

`irr` in the preterite uses `i iste o imos isteis ieron`. An explicit override
registered with `OVR` always wins over the derived form.

## Difficulty score (pure integer)

```
score = 10 * len(form) + 3 * prefix_overlap(form, infinitive)
      + group_weight + 5 * tense_weight + (override ? 7 : 0)
```

`prefix_overlap` counts the leading characters shared by `form` and the
infinitive. `group_weight`: ar=1, er=2, ir=3, irr=5.
`tense_weight`: pres=1, pret=2, fut=3, impf=4, subj=5.

## Statistics

`LEN` reports integer mean (floor of sum/count), minimum, maximum and the
lower median (`sorted[(n-1)//2]`); all zero when the store is empty.

## Error codes

`ERR SYNTAX`, `ERR ID`, `ERR LANG`, `ERR GROUP`, `ERR WORD`, `ERR TENSE`,
`ERR PERSON`, `ERR KEY`, `ERR DUP`, `ERR NOTFOUND`, `ERR NO_UNDO`, `ERR ARG`.
