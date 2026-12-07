# NoteSync+ Model-B Protocol

Input is a UTF-8 line protocol. Blank lines are ignored. Tokens are separated by
ASCII whitespace. Keywords are case-insensitive; identifiers, tags and actors are
case-sensitive. All counters are non-negative integers. Invalid input prints one
`ERR <CODE>` line and processing continues. `EXIT`, `QUIT`, or EOF ends with 0.

## Commands

`CREATE <id> <owner> <words> <tag>` creates revision 1. Words are 0..1000000000.
Identifiers use 1..32 alphanumeric, `_`, `-`, or `.` characters.

`EDIT <id> <delta> <actor>` adds a signed delta to active note words and appends
a new revision. The result must stay in 0..1000000000. A zero delta is rejected.

`SHARE <id> <collaborator>` adds one collaborator (maximum 8); duplicates are
rejected. Sharing does not create a revision.

`REMOVE <id>` tombstones an active note. Revision history is retained.

`RESTORE <id> <version>` copies a saved revision into a new revision and revives
a tombstoned note. The requested revision must exist and differ from the current
version.

`FILTER [owner=<v>] [tag=<v>] [min_words=<n>] [sort=words|id|version]
[order=asc|desc] [top=<n>]` scans active notes. Strings compare by exact value.
Default sort is `words`, default order `desc`, default top is unlimited.

`REPORT` prints global statistics and up to five owner ranks. `REPORT id=<id>`
prints a note and its revision history. `REPORT top=<n>` prints owner ranks only.

## Output and errors

Successful commands begin with `OK`. Notes render as
`NOTE id=.. owner=.. tag=.. words=.. version=.. collaborators=a,b status=active`
(no collaborators render as `-`). Size policy is `small` for words <= 100,
`medium` for words <= 1000, otherwise `large`. Errors are `ERR SYNTAX`,
`ERR TYPE`, `ERR ARG`, `ERR RANGE`, `ERR EXISTS`, `ERR NOT_FOUND`, or `ERR STATE`.
Stats use floor mean, lower median, nearest-rank p90 and owner ranking by words
descending, notes descending, then owner ascending.
