# Space Colony Builder

A deterministic stdin/stdout colony-management engine. Every command is one line;
blank lines are ignored and `QUIT` or EOF exits with status 0. Invalid input prints
an `ERR <CODE>` line and keeps the process alive.

## Commands

- `INIT <planet>` - reset the colony on `TERRA`, `MARS` or `EUROPA`.
- `BUILD <type>` - construct one `HAB`, `MINE`, `SOLAR`, `FARM` or `LAB`.
- `UPGRADE <id>` - raise a structure's level by one, up to level 5.
- `DEMOLISH <id>` - remove a structure and salvage half its invested resources.
- `STEP <ticks>` - advance 1..50 deterministic simulation ticks.
- `QUERY <mode> [arg]` - `STATE`, `ALL`, `TYPE <type>`, `GET <id>`, `TOP <k>` or `STATS`.
- `UNDO` - restore the state before the most recent successful mutation.

Resources are integer `metal`, `energy`, `food` and `science`. Habitats provide
capacity. Mines, solar arrays, farms and labs produce resources but consume energy;
labs also consume food. A colony with insufficient energy browns out for that tick,
and insufficient food causes one colonist to leave. Mars suffers a dust storm every
fifth tick (halved solar output); Europa suffers a cold snap every seventh tick
(halved farm output). Populations grow on even-numbered ticks when food is plentiful
and capacity is available.

All ordering is deterministic: structure listings use ascending id, rankings use
descending score then ascending id, and tied aggregate categories follow the fixed
type order `HAB, MINE, SOLAR, FARM, LAB`.
