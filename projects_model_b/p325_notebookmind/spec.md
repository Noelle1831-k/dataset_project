# NotebookMind — Line Protocol Specification

NotebookMind is a headless brainstorming-notebook engine. One command per line on
`stdin`, one or more result lines on `stdout`. Blank lines are ignored. `EXIT` or
`QUIT` (or plain EOF) terminates with status `0`. Every invalid input prints an
`ERR` line and still exits `0`.

## Grammar

```
line    := VERB field*
field   := key "=" value
```

Keys are lower-case identifiers, values are single tokens from the set
`[A-Za-z0-9_-]`. Unknown or duplicated keys are `ERR SYNTAX`. A token without
`=`, an empty key or an empty value is `ERR SYNTAX`. Numeric letters only, an
optional single leading `-`, at most 9 digits.

Bound identifiers to 1..16 chars, labels to 1..24 chars.

## Vocabulary

* tools: `mind`, `flow`, `diagram`
* palette: `red`, `orange`, `amber`, `green`, `teal`, `blue`, `indigo`,
  `violet`, `gray`
* weight: integer `0..1000` (idea effort/impact points)
* capacity: `32` notebooks, `128` pages, `512` ideas, `96` undo snapshots

## Commands

| Command | Fields | Success output |
| --- | --- | --- |
| `NOTEBOOK` | `id`, `title`, `color` | `OK NOTEBOOK id=<id> color=<c>` |
| `PAGE` | `id`, `nb`, `order`, `title` | `OK PAGE id=<id> nb=<nb> order=<n>` |
| `IDEA` | `id`, `page`, `tool`, `weight`, `label`, `color` | `OK IDEA id=<id> page=<p> weight=<w>` |
| `UPDATE` | `id` + any of `weight`,`label`,`color`,`tool` | `OK UPDATE id=<id> weight=<w> delta=<d>` |
| `REMOVE` | one of `idea`, `page`, `notebook` | `OK REMOVE kind=<k> id=<id> items=<n>` |
| `FIND` | `nb` required; optional `page`,`tool`,`color`,`label`,`min`,`max`,`sort`,`dir`,`limit` | header + ranked `IDX` lines |
| `BOARD` | `nb` required; optional `k` | header + `PAGE` lines |
| `ROLLBACK` | `steps` | `OK ROLLBACK steps=<n> seq=<s>` |

`REMOVE` cascades downward: dropping a page drops its ideas, dropping a
notebook drops every page and idea below it. `items` counts every record erased.

`FIND` sorts by `sort` (default `weight`; one of `weight`,`id`,`label`,`seq`)
then direction `dir` (default `asc`; `asc`/`desc`), with a hard final tie-break
on ascending idea id. `limit` defaults to `10`, range `1..64`. `min`/`max`
bound the weight inclusively (`0..1000`).

```
FIND nb=<nb> total=<t> matched=<m> shown=<s>
IDX <pos> id=<i> weight=<w> label=<l> color=<c> tool=<t> page=<p>
```

`BOARD` ranks the notebook pages by summed idea weight (descending), then page
`order`, then page id. `k` defaults to `5`, range `1..32`.

```
BOARD nb=<nb> pages=<p> ideas=<n> sum=<s> mean_bps=<mb> median=<md> p90=<p9> spread=<sp> outliers=<o>
PAGE <pos> id=<pg> score=<s> ideas=<c> mean_bps=<mb> order=<o>
```

`mean_bps` is the integer floor of `sum * 10000 / count` (basis points, so
`725` weight units mean `7250`). `median` averages the two centre values with
integer floor division. `p90` is the element at index
`floor((9 * count + 9) / 10) - 1` clamped into range. `spread` is `max - min`
and `outliers` counts ideas whose distance from the integer mean exceeds the
`150`-unit band.

## Error codes

`ERR SYNTAX`, `ERR ARG`, `ERR NOTFOUND id=<x>`, `ERR DUP id=<x>`,
`ERR TOOL tool=<x>`, `ERR COLOR color=<x>`, `ERR LIMIT`, `ERR STATE`.

Ordering of validation is fixed: syntax, then argument bounds, then lookup,
then capacity. Failed commands never mutate state and never enter the undo
journal.

## Undo model

Each successful mutating command (`NOTEBOOK`, `PAGE`, `IDEA`, `UPDATE`,
`REMOVE`) pushes the pre-command snapshot. `ROLLBACK steps=n` restores the
snapshot taken before the last `n` mutations, truncates that history, and
reports the resulting sequence number. `n` beyond history is `ERR STATE`.
