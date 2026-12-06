# Smart Receipt — Line Protocol Specification

All amounts are integer cents. All dates are `YYYYMMDD` integers. Every command
reads one line from stdin and writes one or more lines to stdout. Blank lines are
ignored. `QUIT` or EOF terminates with exit code 0. Every invalid input prints
`ERR <CODE>` and the process keeps running.

## Commands

### ADD <rid> <date> <merchant> <amount> <category>
Create a receipt. `rid` is 1..12 chars of letters/digits/underscore. `merchant`
and `category` are 1..24 and 1..16 chars without spaces. `amount` must be
1..100000000. `date` must be a valid calendar day in 1970..2100.
Reply: `OK ADD <rid>`. Errors: `ERR SYNTAX`, `ERR ID`, `ERR DATE`, `ERR AMOUNT`,
`ERR NAME`, `ERR DUP`, `ERR CAPACITY`.

### UPD <rid> <field> <value>
Fields: `amount`, `date`, `merchant`, `category`. Reply `OK UPD <rid>`.
Errors: `ERR SYNTAX`, `ERR NOTFOUND`, `ERR FIELD`, plus field-specific codes.

### DEL <rid>
Reply `OK DEL <rid>`. Errors: `ERR SYNTAX`, `ERR NOTFOUND`.

### GET <rid>
Reply `REC <rid> <date> <merchant> <amount> <category>`.
Errors: `ERR SYNTAX`, `ERR NOTFOUND`.

### LIST <category|*> <min_amount> <max_amount>
Inclusive amount window. Reply `LIST <count>` followed by one `REC` line per
receipt, ordered by amount descending then rid ascending. Errors: `ERR SYNTAX`,
`ERR RANGE` (min > max), `ERR AMOUNT`.

### TOP <k> <category|*> <min_date> <max_date>
Inclusive date window, `k` in 1..100. Reply `TOP <count>` then the best `k`
`REC` lines ordered by amount descending then rid ascending.
Errors: `ERR SYNTAX`, `ERR LIMIT`, `ERR RANGE`, `ERR DATE`.

### STAT <category|*> <min_date> <max_date>
Reply `STAT <count> <total> <mean> <median> <min> <max>`; all zeros when the
selection is empty. `mean` is `total // count`; for an even count `median` is
the floor of the two middle values.

### UNDO
Roll back the most recent ADD/UPD/DEL. Reply `OK UNDO <op> <rid>` where `<op>`
is the reverted command. Errors: `ERR UNDO` when the history is empty.

## Global errors
`ERR SYNTAX` for wrong arity or tokens that cannot be parsed as numbers.
