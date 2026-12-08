# Photo Filter Organizer — CLI Spec (Model B)

Pure stdin -> stdout line protocol. Blank lines ignored. `EOF`, `EXIT`, `QUIT` exit 0.
Unknown/malformed input prints `ERR <CODE>` and continues (exit stays 0).

## Filter record
`id` (string key), `name`, `category` (string, may be `-` for uncategorized),
`style` enum `WARM|COOL|MONO|VINTAGE|NEON`, `rating` integer 0..100,
`tags` list of lowercase tokens separated by `,` (may be `-`), `uses` counter.

## Commands (uppercase verb, then `key=value` fields)

- `REGISTER id=<s> name=<s> category=<s> style=<S> rating=<0..100> tags=<a,b|->`
  -> `OK REGISTERED <id> <style> <rating>`
  Errors: `ERR BAD_SYNTAX`, `ERR BAD_STYLE`, `ERR BAD_RATING`, `ERR DUP_ID`, `ERR EMPTY_FIELD`

- `UPDATE id=<s> [rating=<n>] [style=<S>] [category=<s>] [tags=<list>] [uses=<n>]`
  at least one mutable field required. -> `OK UPDATED <id> <rating> <uses>`
  Errors: `ERR NOT_FOUND`, `ERR NO_FIELDS`, `ERR BAD_RATING`, `ERR BAD_STYLE`, `ERR BAD_USES`

- `REMOVE id=<s>` -> `OK REMOVED <id> <remaining>` ; `ERR NOT_FOUND`

- `ROLLBACK steps=<n>` -> `OK ROLLED_BACK <applied> <remaining_entries>`
  `n` clamps to available journal depth. `ERR BAD_STEPS`

- `FILTER [category=<s>] [style=<S>] [tag=<t>] [min_rating=<n>] [max_rating=<n>]`
  -> `OK FILTER <count>` then one line per match sorted by rating desc, uses desc,
  id asc: `<id> <style> <rating> <uses> <category> <tags>`
  Only the first four predicates apply when supplied; `ERR BAD_RATING`.

- `LEADERBOARD k=<n> [style=<S>]` -> `OK LEADERBOARD <count>` then top-k rows
  ordered by uses desc, rating desc, id asc. `k` clamps to 1..100.
  Row: `<rank> <id> <uses> <rating>`

- `REPORT` -> multi-line metrics block:
  `OK REPORT <total_filters>`
  `CATEGORIES <n>` (+ `<category> <count>` lines, category asc, `-` last)
  `STYLES <n>` (+ `<style> <count>` lines, style enum order)
  `RATING mean=<0..100> median=<n> p90=<n> min=<n> max=<n>`
  `USES total=<n> mean=<n> top=<id>`
  `OUTLIERS <count>` (+ `<id> <rating>` for rating < 60, id asc)
  Empty registry: `OK REPORT 0` then `CATEGORIES 0`, `STYLES 0`,
  `RATING mean=0 median=0 p90=0 min=0 max=0`, `USES total=0 mean=0 top=-`,
  `OUTLIERS 0`.

- `INSPECT id=<s>` -> `OK INSPECT <id>` then `NAME <name>`, `CATEGORY <c>`,
  `STYLE <S>`, `RATING <n>`, `USES <n>`, `TAGS <n> <joined>`.
  `ERR NOT_FOUND`.

## Arithmetic parity
All metrics are non-negative integer floor divisions. Median of even count =
floor((a+b)/2) over the two middle values (sorted ascending). p90 index =
floor(9*(n-1)/10). mean = floor(sum/n). No floats anywhere.
