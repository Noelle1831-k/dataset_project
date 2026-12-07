# SecurePort CLI specification

Line protocol: one command per line on stdin, one or more lines on stdout.
Blank lines are ignored. `QUIT` or EOF terminates with exit code 0.
All arithmetic is exact integer arithmetic. Invalid input prints `ERR <CODE>` and never aborts.

## Entity
A guarded port record: `id` (string, <=16 ascii alnum/'-'), `port` (1..65535),
`proto` (TCP|UDP), `action` (ALLOW|BLOCK), `score` (0..1000), and counters
`hits`, `accepted`, `denied`, `bytes`. Registry capacity is 64 records and the
`(port, proto)` binding is unique.

## Commands
1. `ADD <id> <port> <proto> <action> <score>` -> `OK ADD <id> <port> <proto> <action> <score>`
2. `UPD <id> <score|action|proto> <value>` -> `OK UPD <id> <field> <value>`
3. `DEL <id>` -> `OK DEL <id>`
4. `CONN <id> <bytes> <OK|DENY>` -> `OK CONN <id> <hits> <score> <action>`
   DENY: denied++, hits++, bytes+=n, score += 4 + bytes//512 (capped 1000);
   an ALLOW record reaching score >= 700 auto-escalates to BLOCK.
   OK: accepted++, hits++, bytes+=n, score -= 1 (floored at 0).
5. `LIST [ALL|ALLOW|BLOCK]` -> `LIST <count>` then records sorted by (port, id).
   Record line: `<id> <port> <proto> <action> <score> <hits> <denied>`.
6. `SCAN <lo> <hi> [ALL|ALLOW|BLOCK]` -> `SCAN <count>` then records with
   `lo <= port <= hi`, sorted by (port, id), same record line.
7. `TOP <k>` -> `TOP <count>` then `<rank> <id> <port> <proto> <action> <score> <denied>`
   ordered by score desc, denied desc, port asc, id asc; rank starts at 1.
8. `STATS` -> `STATS <ports> <allow> <block> <hits> <denied> <bytes> <mean> <median> <outliers>`
   mean is floor(total_score/ports), median is the lower-middle average truncated,
   outliers are records with `abs(score-mean)*5 > mean*3`.
9. `UNDO` -> `OK UNDO <kind>` restoring the inverse of the last ADD/UPD/DEL/CONN.

## Error codes
`ERR ARG`, `ERR INT`, `ERR RANGE`, `ERR PROTO`, `ERR ACTION`, `ERR VERDICT`,
`ERR FIELD`, `ERR DUP`, `ERR BUSY`, `ERR FULL`, `ERR NOENT`, `ERR EMPTY`, `ERR SYNTAX`.
