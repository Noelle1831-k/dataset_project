# SecurifyPro Line Protocol

A deterministic headless threat ledger. Input is read line by line; blank lines
are ignored and `QUIT` or EOF exits 0. Every malformed operation prints one
`ERR <CODE>` line and processing continues.

## Records

`<id> <severity> <category> <source>`

- id: integer 1..1000000, unique while active
- severity: integer 1..100
- category: MALWARE, PHISH, FIREWALL, INTRUSION
- source: 1..32 characters from A-Z a-z 0-9 . _ -

Risk is computed with exact integers:
`severity * category_weight + source_occurrences * 7 + id % 5`,
where weights are MALWARE 5, PHISH 4, FIREWALL 3, INTRUSION 2.

## Commands

- `ADD id severity category source` -> `OK ADD <id>`
- `UPDATE id severity category source` -> `OK UPDATE <id>`
- `DELETE id` -> `OK DELETE <id>`
- `UNDO` -> `OK UNDO <ADD|UPDATE|DELETE>` or `ERR EMPTY`
- `LIST category min max` -> `COUNT n`, then each
  `id severity category source risk`, sorted by severity descending, id ascending.
  Use `ALL` for every category; min and max are inclusive 0..100.
- `TOP k` -> `COUNT n`, then `id risk severity`, sorted by risk descending,
  severity descending, id ascending. At most k rows (1..1000).
- `PLAN capacity` -> `VALUE <sum>`, `COST <sum>`, `COUNT n`, `IDS ...`.
  Zero-one knapsack over active threats; cost is ceil(severity/10), value is
  risk. Items are considered in ascending id order and only strict improvements
  replace a DP cell. Capacity is 0..500.
- `STATS` -> COUNT, TOTAL, MEAN (floor(total*100/count), 0 when empty),
  MEDIAN (floor of two central values when even), MAX, MIN, UNDO depth,
  then CAT counts in category order.

## Errors

`ERR CMD`, `ERR ARGS`, `ERR TYPE`, `ERR RANGE`, `ERR CAT`, `ERR SRC`,
`ERR DUP`, `ERR NOENT`, `ERR EMPTY`.
