# p025_code_review_assistant -- Code Review Assistant (line protocol)

Reads lines from stdin, prints to stdout. Blank / whitespace-only lines are ignored.
`EOF` or `QUIT` terminates: exit code 0. All invalid input -> `ERR <CODE>` on stdout, exit code 0.

## Entry model
id     auto assigned, smallest free positive integer (reused after UNDO/DEL).
text   raw code text (length <= 4000 else ERR TEXT_TOO_LONG). Tokens = text split on whitespace.
rev    revision, starts at 1, +1 on every UPDATE.
Each revision (including the original ADD) pushes a history record {rev, chars, score}.

## Rules (over tokenised text)
- R1 long_line     : number of physical lines with length > 60 chars. sev 2 each.
- R2 forbidden     : token in per-language forbidden set -> sev 3 each occurrence.
                     py: eval, goto ; js: eval, debugger ; cpp: goto, using_namespace ; c: goto, strcpy
- R3 duplicate     : distinct non-group token appearing >= 3 times -> sev 1 each such token.
- R4 deep_nest     : token whose line prefix (text before token on that line) contains >= 4 '{' -> sev 2 each.
- R5 group_missing : group label token `GRP-a-b` (a<=b). For each distinct label, ids a..b missing
                     from the group contribute sev 2 each. Detail lists first missing id then '...' + count.
- R6 naming        : token that is all [A-Za-z_] with len>=3 and has no lowercase letter -> sev 1 each occurrence.

total = sum of severities of all violations. score = max(0, 100 - total*5); grade from score:
A >= 90, B >= 75, C >= 60, D >= 40, else F.

Review violations rendered sorted by (line asc, rule asc); line 0 for R2/R5 violations.

## Commands (exactly these arities)
ADD <text...>          -> `OK <id>`                         ERR MISSING_TEXT / TEXT_TOO_LONG
UPDATE <id> <text...>  -> `OK <id> r<rev>`                   ERR BAD_ID / NO_ENTRY / MISSING_TEXT / TEXT_TOO_LONG
DEL <id>               -> `OK <id>`                          ERR BAD_ID / NO_ENTRY
REVIEW <id>            -> `REVIEW <id> score=<s> grade=<G> lines=<L> viol=<k>` then k lines `  <rule> line=<ln> <detail>`
                          ERR BAD_ID / NO_ENTRY
SCORE <id>             -> `SCORE <id> score=<s> grade=<G> total=<t>`    ERR BAD_ID / NO_ENTRY
RULES                  -> `RULES 6` then `  <rule> sev=<s> <description>`
TOP <n>                -> `TOP <k>` then `  #<i> id=<id> score=<s> grade=<G> rev=<r>`
                          ordered score desc, id asc; k=min(n, entries)  ERR BAD_COUNT / EMPTY
HISTORY <id>           -> `HISTORY <id> revs=<r>` then `  r<i> chars=<c> score=<s>`   ERR BAD_ID / NO_ENTRY
UNDO <k>               -> `UNDO <k> applied=<a> entries=<n>` reverts last k mutations, a=min(k,available)
                          ERR BAD_COUNT
STATS                  -> `STATS entries=<n> best=<id> worst=<id> avg=<s> letters=<A/B/C/D/F counts>`
                          ERR EMPTY
HELP                   -> `HELP` then one line per command
ERR codes: SYNTAX | BAD_ID | NO_ENTRY | MISSING_TEXT | BAD_COUNT | EMPTY | TEXT_TOO_LONG
