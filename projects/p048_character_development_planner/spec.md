# Character Development Planner

A deterministic stdin/stdout planner for role-playing character builds. Every value is an
integer, every mutation is snapshot-undoable, and all output is stable ASCII.

## Commands

* `INIT <level> <xp> <skill_points>` - clear the catalog, build and history; validate ranges
  `1..100`, `0..1000000000`, `0..1000000000`.
* `ADD <id> <name> <cost> <power> <tier> <req_level>` - register a catalog skill. IDs are
  unique (`1..1000000`), names are `1..31` alphanumeric/underscore/hyphen tokens, costs are
  `1..100000`, powers `0..100000`, tiers `1..5`, requirements `1..100`. Capacity is 200.
* `PLAN <id> <rank>` - set a skill rank in `0..5`. Raising rank costs `(new-old)*cost`
  points and requires character level >= requirement; lowering rank (including rank zero)
  refunds the same amount. Rank zero means the skill is not learned.
* `UNDO` - restore the complete state before the latest effective ADD or PLAN.
* `LIST <tier> <max_cost>` - list matching catalog skills by ascending ID. Tier zero means
  any tier; `max_cost` is inclusive and applies to the per-rank cost.
* `TOP <k>` - rank learned skills by contribution `power*rank + (tier-1)*10*rank`;
  descending score, then ascending ID. At most `k` rows.
* `STATS` - one aggregate line with learned count, total ranks, invested points, base power,
  tier bonus, set synergy, total power, efficiency basis points and best skill ID.
* `QUIT` or EOF exits with status zero. Blank lines are ignored.

## Scoring

`base = sum(power * rank)`, `tier_bonus = sum((tier-1)*10*rank)` for learned skills.
For every tier with at least two learned skills, `synergy += tier * 5`.
`total = base + tier_bonus + synergy`. `efficiency = total*10000 // invested` when
`invested > 0`, otherwise zero. All division is floor division on non-negative integers.

## Errors

Invalid input emits one `ERR <CODE>` line and does not mutate state. Codes include
`CMD`, `ARGS`, `ARG` (numeric syntax/range), `NAME`, `DUP`, `FULL`, `ID`, `RANK`,
`LEVEL`, `POINTS`, `EMPTY`. The process always exits zero.
