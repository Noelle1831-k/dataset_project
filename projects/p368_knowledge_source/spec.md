# Knowledge Source Protocol

A deterministic, line-oriented reference-library engine. Commands are read from
standard input until EOF or the standalone command `QUIT`. Blank lines are
ignored. Every invalid operation prints one `ERR <CODE>` line and leaves the
state unchanged; errors never terminate the process.

## State

Each source has a unique identifier, a one-token title, a one-token category,
an integer publication year, an integer rating, bookmark/highlight flags, and
an ordered list of note tokens. The store holds at most 256 sources. At most 64
successful mutations are retained for rollback.

Identifiers use 1-24 characters from letters, digits, `_`, and `-`. Titles and
categories are printable one-token strings; titles are at most 48 characters,
categories at most 24. Notes are one-token strings of at most 48 characters,
with at most 16 notes per source.

## Commands

- `ADD <id> <title> <category> <year> <rating>` creates a source and prints
  `OK ADD <id>`. Year is 0..2100, rating is 0..100.
- `EDIT <id> <field> <value>` mutates one field and prints
  `OK EDIT <id> <field>`. Fields are `title`, `category`, `year`, `rating`,
  `bookmark`, `highlight`, and `note`. The two flags accept 0 or 1. A note
  appends to the source's note list.
- `DEL <id>` removes a source and prints `OK DEL <id>`.
- `SEARCH <keyword> [category] [min-rating]` performs case-insensitive
  substring matching over titles, categories, and notes. Optional filters must
  be supplied in order. It prints `RESULT <count>` and then one
  `HIT <id> <relevance> <rating> <year> <bookmark> <highlight> <notes> <title> <category>`
  per source. HITS are sorted by relevance descending, rating descending, year
  descending, then identifier ascending. Relevance is 80 for an exact title,
  40 for a title substring, 15 for a category substring, and 10 per matching
  note.
- `RANK <k> [category]` prints `RANK <count>` and then
  `ENTRY <position> <id> <score> <rating> <year>`. Score is
  `rating*100 + year + bookmark*30 + highlight*20 + notes*10`. Ordering is
  score descending, rating descending, year descending, identifier ascending.
- `STATS [category]` prints
  `STATS <count> <avg_rating> <median_rating> <bookmarks> <highlights> <notes> <min_year> <max_year>`.
  Average and median are integer floor values; median of an even-sized set is
  the floor of the two middle values. Empty selections use zeroes.
- `UNDO` restores the state before the most recent successful mutation and
  prints `OK UNDO <action>`. With no history it prints `ERR UNDO`.

Unknown commands produce `ERR CMD`; arity or lexical failures produce `ERR ARG`;
numeric range failures produce `ERR RANGE`; duplicate, missing, full, and
unknown-field operations produce `ERR DUP`, `ERR MISS`, `ERR FULL`, and
`ERR FIELD` respectively.
