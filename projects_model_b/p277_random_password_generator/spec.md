# Deterministic Password Recipe Engine

Line protocol: one command per line, whitespace-separated `key=value` arguments.
Blank lines are ignored; `EXIT`, `QUIT` or EOF terminates with status 0.

## Commands

- `CREATE id=<id> len=<4..128> upper=<0|1> lower=<0|1> digits=<0|1> symbols=<0|1> ambiguous=<0|1> seed=<1..2147483647>`
  Adds a unique recipe. At least one character class must be enabled and `len` must cover all enabled classes.
- `UPDATE id=<id> [len=] [upper=] [lower=] [digits=] [symbols=] [ambiguous=] [seed=]`
  Replaces selected policy fields, invalidates the stored password and increments the recipe version.
- `REMOVE id=<id>` deletes a recipe.
- `GENERATE id=<id>` uses the stored seed and a 32-bit xorshift stream to create a stable password.
  Each enabled class contributes at least one character; the result is shuffled deterministically.
- `FILTER [id=] [min_len=] [max_len=] [generated=] [min_score=] [has_symbols=] [ambiguous=]`
  Returns matching recipes sorted by id.
- `RANK limit=<1..20>` ranks recipes by score descending, length descending, then id ascending.
- `ROLLBACK steps=<n>` reverses the most recent mutations in LIFO order.

## Output and Errors

Success lines start with `OK`, `PASSWORD`, `FILTER`, `TOP`, or `RANK`.
Invalid input prints exactly `ERR <CODE>` and never crashes. Error codes are
`E_CMD`, `E_SYNTAX`, `E_ARG`, `E_RANGE`, `E_NOT_FOUND`, `E_DUPLICATE`,
`E_ROLLBACK`, and `E_EMPTY`.
