# Board Game Recommendation Assistant

## Interface
The engine reads whitespace-delimited command lines from stdin and writes one or
more result lines. Commands are case-insensitive; keys are lower-case. Blank
lines are ignored. `EXIT` and `QUIT` stop the process with status 0.

## Catalog commands
- `REGISTER id=<id> name=<name> min_players=<n> max_players=<n> minutes=<n> complexity=<1..5> rating=<0..100> themes=<csv>`
  Adds a game. IDs and names use ASCII letters, digits, `_` or `-`.
- `UPDATE id=<id> [name=...] [min_players=...] [max_players=...] [minutes=...] [complexity=...] [rating=...] [themes=...]`
  Applies one or more changes atomically; at least one field is required.
- `REMOVE id=<id>` removes an existing game.
- `PREF players=<1..12> minutes=<5..600> complexity=<1..5> [themes=<csv>] [top=<1..50>]`
  Replaces the active recommendation profile. `top` defaults to 5.
- `ROLLBACK steps=<n>` restores the state before the last `n` successful
  mutations. It fails when `n` exceeds retained history.
- `STATS` reports integer catalog aggregates.
- `RECOMMEND [top=<n>]` ranks eligible games; a supplied top overrides the
  profile's top.

## Recommendation rules
A game is eligible when its player range contains the profile's player count and
its playing time does not exceed the profile's minute limit. The integer score
(0..10000) is:

```
2000 + 2500*min(pm,gm)//max(pm,gm) + (2000 - 300*abs(gc-pc))
     + (500*matched_themes capped at 1500, or 1000 when no themes requested)
     + 20*rating
```

Ranking is descending score, descending rating, ascending name, ascending id.

## Outputs
Successful mutation lines begin with `OK`. Recommendations begin with
`OK RECOMMEND count=N`, followed by `GAME rank=...` rows. Errors are single
`ERR <CODE> [detail]` lines and never terminate the process. Codes include
`SYNTAX`, `DUP_KEY`, `UNKNOWN_KEY`, `MISSING`, `BAD_TYPE`, `BAD_ARG`,
`UNKNOWN_COMMAND`, `EXISTS`, `NOT_FOUND`, `EMPTY_HISTORY`, `RANGE`.
