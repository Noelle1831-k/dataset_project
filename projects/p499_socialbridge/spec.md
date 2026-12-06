# SocialBridge Line Protocol

All input is read from standard input, one command per line. Blank and
whitespace-only lines are ignored. A line equal to `EOF` or `QUIT` exits with
status 0. Every accepted command writes deterministic text to standard output.
All errors print one `ERR <CODE>` line and never terminate the process.

## Values

- `id`: 1..16 characters from `A-Z a-z 0-9 _`.
- `role`: `student`, `grad`, or `pro`.
- `field`: 1..12 lowercase letters.
- `score`: integer 0..100 inclusive.
- `capacity`: integer 0..10 inclusive. Students and graduates must use 0.
- `text`: non-empty words separated by ASCII spaces, normalized to one space;
  at most 60 characters and restricted to printable ASCII except quotes and
  backslashes.

Commands are case-sensitive. Invalid counts, numbers, identifiers, roles,
fields, scores, capacities, text, or actions produce `ERR ARGS` or a more
specific validation code. Failed commands do not change state and are not
undoable.

## PROFILE

```
PROFILE ADD <id> <role> <field> <score> <cap>
PROFILE UPDATE <id> <field> <score> <cap>
PROFILE DEL <id>
```

`ADD` creates a profile and prints `OK PROFILE <id>`. A duplicate id reports
`ERR EXISTS`. `UPDATE` changes the field, score, and capacity, preserving the
role; an unknown id reports `ERR NOUSER`. For a professional, the new capacity
may not be lower than the current accepted request count (`ERR CAPACITY`).
`DEL` removes an unreferenced profile. If any request or message references the
profile, deletion reports `ERR BUSY`.

## REQUEST

```
REQUEST NEW <student_id> <pro_id>
REQUEST RESPOND <request_id> <accept|decline>
```

`NEW` requires a student or graduate as the first id and a professional as the
second, prints `OK REQUEST rN`, and rejects self requests, duplicate pairs, and
bad roles. The request becomes `pending`. `RESPOND` accepts a pending request
only when the professional still has capacity; acceptance prints
`OK REQUEST rN ACCEPTED`, declining prints `OK REQUEST rN DECLINED`. Responding
again reports `ERR REQSTATE`.

## SEARCH

```
SEARCH <role|*> <field|*> <min_score>
```

Filters all profiles by role, field, and inclusive minimum score, then sorts by
score descending and id ascending. Output is `RESULTS <n>` followed by one line
per match: `<id> <role> <field> <score> <cap> <accepted>`, where `accepted` is
the number of accepted requests involving the profile.

## RANK

```
RANK <k>
```

Considers professionals only and sorts by accepted requests descending, score
descending, then id ascending. At most `k` rows (1..20) are printed after a
`RANKING <n>` header, each as `<id> <accepted> <score>`.

## MSG

```
MSG SEND <from_id> <to_id> <text>
MSG INBOX <id>
```

A message is allowed only between two profiles joined by an accepted request.
`SEND` prints `OK MSG mN`; otherwise `ERR NOTCONNECTED`. `INBOX` lists messages
received by the given profile in sequence order after an `INBOX <n>` header,
one per line as `mN <sender> <text>`.

## UNDO

```
UNDO <n>
```

Reverts up to `n` (1..999) successful state-changing commands in reverse order.
It prints `OK UNDO <actual>`; when no history exists, actual is 0. Undo itself
is not recorded. Sequence counters are monotonic and are not rewound.

## STATS

```
STATS
```

Prints exactly one line:

```
STATS users=<u> pros=<p> students=<s> requests=<r> pending=<pn> accepted=<a> declined=<d> messages=<m> avg_score=<avg> top_field=<field> accept_rate=<bps> fill=<bps>
```

`students` includes both `student` and `grad`. `avg_score` is integer floor.
`top_field` is the most common profile field, ties broken lexicographically
ascending, or `none`. `accept_rate` is accepted/resolved in basis points, and
`fill` is accepted request count over total professional capacity in basis
points; both use integer floor and are 0 when their denominator is 0.
