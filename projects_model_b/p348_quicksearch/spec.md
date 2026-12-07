# QuickSearch Model-B CLI Specification

All input is a newline-delimited stdin stream. Blank lines are ignored. Tokens are
single ASCII words; key/value arguments use `key=value`. Every malformed command
prints one `ERR <CODE>` line and execution continues. `EXIT` or `QUIT` prints
`BYE` and exits with status 0. Unknown commands print `ERR UNKNOWN_CMD`.

## Commands
- `REGISTER id=N title=T author=A year=Y genre=G words=W rating=R` adds a book.
  All seven fields are required. Text fields are at most 48/32/20 characters.
- `UPDATE id=N [title=T] [author=A] [year=Y] [genre=G] [words=W] [rating=R]`
  changes at least one mutable field of an existing book.
- `REMOVE id=N` deletes an existing book.
- `SEARCH query=Q [limit=K]` performs a weighted case-insensitive search over
  title, author and genre, then ranks by score, rating, and id.
- `FILTER [genre=G] [year_min=Y] [year_max=Y] [min_words=W] [max_words=W]
  [min_rating=R] [sort=rating|year|words|title|id] [order=asc|desc] [limit=K]`
  applies inclusive predicates and deterministic sorting.
- `ROLLBACK steps=K` restores the state before the last K successful mutations.
- `EXIT` ends the session.

Successful mutations print `OK <COMMAND> ...`; SEARCH/FILTER print a count header,
canonical `RESULT` rows, and one `STATS` footer. Integer arithmetic is used
throughout: mean rating is floor-divided and median year is the lower median.
