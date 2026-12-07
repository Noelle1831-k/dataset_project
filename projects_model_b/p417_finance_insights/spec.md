# Finance Insights - line protocol

Input is UTF-8 stdin, one command per line; blank lines are ignored. All amounts are
positive integer cents (1..1000000000). IDs are 1..24 alphanumeric/underscore/hyphen
tokens. Commands and kinds are case-insensitive; categories are stored lowercase.
`EXIT` or `QUIT` and EOF stop successfully.

## Commands
- `ACCOUNT <id> <name>`: create an empty account.
- `RECORD <txn> <account> <amount> <category> <kind>`: kind is `income|expense`.
  Income increases net; expense decreases it. Output includes the signed delta and net.
- `UPDATE <txn> <amount> <category>`: replace amount/category of an existing transaction.
- `REMOVE <txn>`: delete a transaction and reverse its effect.
- `FILTER <account> <kind|all> <min> <max>`: inclusive amount range (min <= max),
  output ordered by amount descending, then transaction id ascending.
- `REPORT <account>`: totals, count, integer median amount, savings rate in basis
  points (net*10000/income, truncated toward zero), and top category by total amount
  (ties by name).
- `REPORT top <k>`: accounts ordered by net descending, id ascending; 1 <= k <= 20.
- `ROLLBACK <n>`: undo the last n successful mutations, 1 <= n <= journal depth.

Successful output starts with one `OK` summary line; detail rows use `TX`/`RANK`.
Invalid input prints exactly `ERR <CODE>` and keeps running with exit code 0.
Codes: SYNTAX, UNKNOWN, BAD_ARG, ACCOUNT_DUP, ACCOUNT_NOT_FOUND, TXN_DUP,
TXN_NOT_FOUND, BAD_AMOUNT, BAD_KIND, BAD_RANGE, EMPTY_JOURNAL.
