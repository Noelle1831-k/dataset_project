# SocialBridge line protocol

Input is one command per line. Blank lines are ignored. Tokens are `key=value`.
Every invalid command prints one `ERR <CODE>` line and keeps the process alive.
`EXIT`, `QUIT`, or EOF ends the process with status 0.

## Profiles
`REGISTER id=<id> name=<name> role=<student|pro> field=<field> city=<city> [yoe=<0..60>] [capacity=<0..10>]`
Students must have yoe=0 and capacity=0. Professionals default to yoe=0 and capacity=1.
`UPDATE id=<id> [field=] [city=] [yoe=] [capacity=]` changes supplied fields.
`REMOVE id=<id>` removes the profile and all of its mentorship requests.

## Mentorship
`MENTOR action=request mentor=<pro-id> mentee=<student-id>`
Creates a pending request and prints `OK REQUEST ...`.
`MENTOR action=accept|decline req=<R-id>`
Resolves a pending request. Acceptance is refused when the mentor is inactive or at capacity.
`ERR CAPACITY` leaves the request pending. A mentor cannot exceed `capacity` accepted requests.

## Discovery and reporting
`SEARCH [role=student|pro] [field=] [city=] [minyoe=<n>] [top=<1..20>]`
Defaults to professionals and five rows. Only active profiles match. Ranking is score descending,
then yoe descending, then id ascending. Score of a professional is:
`max(0, 100*yoe + 10*capacity + 5*accepted - 2*declined)`.
The result includes ROW lines and one SUMMARY line.
`REPORT` emits user/request totals, yoe rollups, and the leading field.

## History
Every successful mutation first records a complete state snapshot.
`ROLLBACK steps=<n>` restores the state before the newest n mutations, then discards those entries.
`steps` must be at least 1 and no larger than the number of recorded mutations.

## Error codes
`SYNTAX`, `BAD_ARG`, `UNKNOWN`, `EXISTS`, `NOTFOUND`, `STATE`, `CAPACITY`, `RANGE`, `EMPTY`.
