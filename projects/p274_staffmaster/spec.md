# StaffMaster CLI Specification

StaffMaster is a deterministic, turn-based workforce simulator. Each line of stdin is
one command; output is written to stdout. Blank lines are ignored, `QUIT` or EOF exits 0.
Commands are case-insensitive; identifiers are case-sensitive.

## Commands
- `INIT <capacity> <budget>`: reset the company. capacity 1..200, budget 0..1000000.
- `HIRE <id> <name> <role> <skill> <salary> <morale>`: add an employee. id/name are
  tokens (<=24 alphanumeric, `_` or `-`), role is DEV/OPS/SALES/HR, skill and morale
  are 0..100, salary 1..5000. Employee starts IDLE with 40 assigned hours.
- `ACT <id> train <amount>`: spend 75 per point, raise skill (cap 100), amount 1..20.
- `ACT <id> feedback <delta>`: change morale by delta (-20..20), clamped to 0..100.
- `ACT <id> assign <task> <hours>`: task is IDLE/DEV/OPS/SALES/SUPPORT/HR, hours 1..80.
- `FIRE <id>`: remove the employee.
- `TICK <weeks>`: simulate 1..52 weekly payroll cycles atomically. Payroll is charged
  up front; morale fatigue then reduces morale and assigned work raises skill.
- `UNDO`: restore the state before the latest successful mutating command.
- `REPORT STATE`: one summary line.
- `REPORT FILTER <role|ALL> <min_skill> <min_morale>`: matching employees by id.
- `REPORT TOP <k>`: best productivity scores, ties by id ascending.
- `REPORT STATS`: integer aggregate workforce statistics.

## Determinism
All arithmetic is integer based. Productivity is
`skill*morale//100 + task_bonus - abs(hours-40)//10`, clamped to 0..120.
Task bonuses: DEV 5, OPS 3, SALES 4, SUPPORT 2, HR 1, IDLE 0.
Averages use floor division. Invalid syntax or domain values print `ERR <CODE>` and
leave all state untouched. Every accepted command exits 0; QUIT/EOF also exit 0.
