# Nature Explorer Field Journal

The program reads whitespace-separated commands from standard input and writes one
or more result lines for every accepted command. Blank lines are ignored. End of
input and an exact `QUIT` line both terminate with exit code 0.

## Vocabulary

- Kinds: `plant`, `animal`, `fungus`, `bird`
- Habitats: `forest`, `meadow`, `wetland`, `mountain`, `coast`
- Names: 1..32 ASCII letters, digits, `_`, or `-`
- Rarity: integer 1..100
- Sighting count: integer 1..999

## Commands

### `ADD <kind> <habitat> <rarity> <count> <name>`
Creates an observation with the next automatic ID. Prints `OK <id>`.

### `UPDATE <id> <field> <value>`
Changes one field of an existing observation. Fields are `kind`, `habitat`,
`rarity`, `count`, or `name`. Prints `OK <id>`.

### `DEL <id>`
Deletes an observation. Prints `OK <id>`.

### `LIST <kind|ALL> <habitat|ALL> [min_rarity]`
Lists matching observations in ascending ID order. Each record is
`id|kind|habitat|rarity|count|name`, followed by `END <count>`. The optional
minimum rarity defaults to 0.

### `RANK <k> <habitat|ALL>`
Ranks records by conservation score `rarity*100 + count` descending, then name
ascending, then ID ascending. Prints at most `k` lines of the form
`pos|id|kind|habitat|rarity|count|name|score`, then `END <printed_count>`.

### `STATS <habitat|ALL>`
Prints `STATS <n> <rarity_sum> <mean> <median> <min> <max> <unique_names>
<sighting_sum>`. Mean is floor(sum/n). Median is the middle rarity, or the
floor of the two middle values' average. Empty collections use zeroes.

### `UNDO`
Reverses the most recent successful `ADD`, `UPDATE`, or `DEL`. Prints
`OK UNDO ADD`, `OK UNDO UPDATE`, or `OK UNDO DEL`. With an empty history it
prints `ERR EMPTY`.

## Errors

Malformed arity or numeric syntax prints `ERR ARG`. Recognized values outside a
domain, or unknown enums/fields, print `ERR DOMAIN`. Unknown IDs print
`ERR MISSING`; unknown commands print `ERR CMD`; an empty undo history prints
`ERR EMPTY`; a full store prints `ERR LIMIT`. All errors leave the state
unchanged and exit code remains 0.
