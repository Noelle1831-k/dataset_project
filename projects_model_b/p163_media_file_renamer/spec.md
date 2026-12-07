# Media File Renamer — Model-B Protocol

## Engine
The program reads whitespace-separated, line-oriented commands from stdin and writes
one or more result lines to stdout. Blank lines are ignored. `EXIT`, `QUIT`, or EOF
stops the loop with exit status 0. Every command failure emits exactly one `ERR <CODE>`
line and processing continues. Field tokens use `key=value`; unknown, duplicate, or
missing fields are rejected.

## Values
- `id`: 1..16 chars, lowercase letters, digits, `_`; globally unique.
- `name`: 5..60 chars, letters/digits/`._-`, with a non-empty stem and a 1..5 char extension.
- `kind`: one of `audio`, `image`, `video`.
- `size`: integer in `0..1000000000`.
- `folder`: 1..30 chars, letters/digits/`._-`, not the reserved word `all`.

## Commands
- `REGISTER id=<id> name=<name> kind=<kind> size=<n> folder=<folder>`
  Output: `OK REGISTER id=<id> total=<count>`
- `UPDATE id=<id> field=<name|kind|size|folder> value=<value>`
  Output: `OK UPDATE id=<id> field=<field> value=<value>`
- `RENAME mode=<prefix|suffix|template> value=<text> [kind=<kind|all>]
  [folder=<folder|all>] [dest=<folder>] [dry=<0|1>]`
  Applies in ascending id order to matches. Prefix/suffix operate on the stem and keep
  the extension. Template replaces `{id}`, `{kind}`, and `{idx}` (1-based match index).
  New names are made globally unique by appending `_2`, `_3`, ... before the extension.
  Each changed file prints `RENAME id=<id> old=<old> new=<new>`. The footer is
  `OK RENAME dry=<n> changed=<count>`. `dry=1` computes but does not mutate.
- `REMOVE id=<id>` Output: `OK REMOVE id=<id> total=<count>`
- `FILTER [kind=<kind|all>] [min=<n>] [max=<n>] [folder=<folder|all>]
  [sort=<id|name|size|kind>] [order=<asc|desc>] [limit=<0..1000>]`
  Prints `RESULT count=<shown> total=<matched>`, then
  `FILE id=<id> name=<name> kind=<kind> size=<n> folder=<folder>` rows.
  Bounds are inclusive. Ties always use ascending id, even for descending order.
- `REPORT by=<kind|folder>`
  Prints sorted groups and mean/median/min/max/p90 integer statistics, then
  `OK REPORT groups=<n> files=<n> total=<n>`.
- `ROLLBACK [steps=<n>]`
  Reverts the last `n` mutations (default 1), including registerions, updates,
  renames, and removals. Output: `OK ROLLBACK steps=<n> remaining=<n>`.

## Error codes
`ERR CMD`, `ERR SYNTAX`, `ERR ARG`, `ERR NUM`, `ERR VALUE`, `ERR EXISTS`,
`ERR NOTFOUND`, `ERR EMPTY`.

## Statistical conventions
All statistics are integer floor values. Median of an even list is the floor of
the two central values' sum divided by two. p90 uses the 1-based nearest-rank
index `ceil(0.90 * n)`, clamped to the last element.
