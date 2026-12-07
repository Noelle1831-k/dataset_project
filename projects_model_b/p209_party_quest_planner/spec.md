# Party Quest Planner (Model B)

A deterministic stdin/stdout quest-planning engine. Every command is one line of
whitespace-separated `KEY=value` tokens. Invalid input prints `ERR <CODE>` and the
process stays alive with exit status 0. Blank lines are ignored; `EXIT` and `QUIT`
end the session with `BYE`.

## Commands

- `INIT party=<name> capacity=<1..12>` starts a new party exactly once.
- `REGISTER member=<id> name=<name> role=<tank|healer|dps|support>` adds a member.
- `QUEST quest=<id> title=<name> difficulty=<1..5> reward=<10..500>` creates a quest.
- `ASSIGN quest=<id> member=<id>` adds up to three members to an open quest.
- `ADVANCE quest=<id> points=<1..100>` advances an active quest; role diversity and
  team size contribute integer bonuses. Reward is credited when the quest completes.
- `ROLLBACK steps=<1..8>` restores a prior successful state snapshot.
- `REPORT view=<summary|quests|members|quest|history> ...` prints deterministic reports.
- `EXIT` / `QUIT` closes the session.

## Output conventions

Identifiers are canonical uppercase; roles are lowercase. Progress percentages are
integer basis points in `0..10000`. Reports sort explicitly with an identifier
tie-break and never depend on hash-map iteration order.
