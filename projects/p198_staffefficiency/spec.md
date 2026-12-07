# StaffEfficiency CLI Specification

StaffEfficiency is a deterministic, turn-based management simulation. Each input line is
one command. Blank lines are ignored. `QUIT` and end-of-input terminate with exit code 0.
All arithmetic is integer arithmetic and all failures are reported as `ERR <CODE>` without
changing game state.

## State

A game has a budget, a capacity (1..16), a tick number and at most `capacity` employees.
An employee has an integer id, role word, skill, performance, wage, training count,
completed-task count and an optional active task. Active tasks store a task word,
priority (1..5) and remaining effort (1..100).

## Commands

- `INIT <budget> <capacity>` resets the whole game. Budget is 0..1000000000.
- `HIRE <id> <role> <skill> <wage>` adds an employee. Skill 0..100, wage 1..10000.
- `ASSIGN <id> <task> <priority> <effort>` gives an idle employee one task.
- `FEEDBACK <id> <delta>` adjusts performance by -20..20, clamped to 0..100.
- `TRAIN <id> <program>` spends budget: program 1 costs 50 and gives +4 skill/+2
  performance; program 2 costs 100 and gives +7/+3; program 3 costs 150 and gives +10/+5.
- `FIRE <id>` removes an employee and any active task.
- `TICK` pays every wage once, advances time, progresses tasks by `1 + skill // 20`,
  completes tasks whose effort is covered (performance gain `2 + priority * 2`), and
  applies a one-point idle-performance decay to unassigned staff.
- `UNDO` restores the state before the most recent successful mutating command.
- `LIST` prints all employees in ascending id order.
- `QUERY <role>` prints employees with that exact role in ascending id order.
- `RANK <k>` ranks at most k employees by efficiency, descending, then id ascending.
- `STATS` prints aggregate workforce measurements.
- `QUIT` prints `OK QUIT` and exits.

Efficiency is `100 + skill*3 + performance*5 + completed*8 + trainings*2 - wage//100`.
It is intentionally an integer score so every language produces identical ordering.

## Output

Successful operations start with `OK`. List-like operations first print their result count.
Employee records are `E id role skill performance wage trainings completed task priority effort`;
an idle task is printed as `- 0 0`. Ranking records are `R rank id efficiency`.

## Error codes

`ARG` (syntax or range), `NOT_INIT`, `DUP`, `CAP`, `NOEMP`, `BUSY`, `BUDGET`, `STATE`, `CMD`.
Invalid commands do not mutate state or consume an undo slot.
