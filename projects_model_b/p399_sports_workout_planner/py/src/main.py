"""Table-driven command router and stdin-to-stdout protocol loop."""
import sys

from domain import GOALS, SPORTS
from journal import JournalLog
from lexer import parse_choice, parse_id, parse_int, tokenize
from metrics import render_rank, render_report
from ops import OperationEngine
from registry import Registry
from search import METRICS, rank_plans


def command_plan(tokens, engine):
    """Decode and execute a PLAN command."""
    if len(tokens) != 6:
        return ["ERR ARG"]
    plan_id = parse_id(tokens[1])
    sport = parse_choice(tokens[2], SPORTS)
    goal = parse_choice(tokens[3], GOALS)
    weeks = parse_int(tokens[4], 1, 12)
    weekly = parse_int(tokens[5], 1, 14)
    if None in (plan_id, sport, goal, weeks, weekly):
        return ["ERR ARG"]
    return engine.create(plan_id, sport, goal, weeks, weekly)


def command_log(tokens, engine):
    """Decode and execute a LOG command."""
    if len(tokens) != 6:
        return ["ERR ARG"]
    plan_id = parse_id(tokens[1])
    sets = parse_int(tokens[2], 1, 12)
    reps = parse_int(tokens[3], 1, 100)
    load = parse_int(tokens[4], 0, 400)
    rpe = parse_int(tokens[5], 1, 10)
    if None in (plan_id, sets, reps, load, rpe):
        return ["ERR ARG"]
    return engine.log(plan_id, sets, reps, load, rpe)


def command_adjust(tokens, engine):
    """Decode and execute an ADJUST command."""
    if len(tokens) != 4:
        return ["ERR ARG"]
    plan_id = parse_id(tokens[1])
    weekly = parse_int(tokens[2], 1, 14)
    goal = parse_choice(tokens[3], GOALS)
    if None in (plan_id, weekly, goal):
        return ["ERR ARG"]
    return engine.adjust(plan_id, weekly, goal)


def command_report(tokens, registry):
    """Decode and render a REPORT command."""
    if len(tokens) != 2:
        return ["ERR ARG"]
    plan_id = parse_id(tokens[1])
    if plan_id is None:
        return ["ERR ARG"]
    plan = registry.get(plan_id)
    if plan is None:
        return ["ERR NOT_FOUND"]
    return render_report(plan)


def command_rank(tokens, registry):
    """Decode, sort and format a RANK command."""
    if len(tokens) != 4:
        return ["ERR ARG"]
    sport = parse_choice(tokens[1], SPORTS)
    metric = parse_choice(tokens[2], METRICS)
    limit = parse_int(tokens[3], 1, 10)
    if None in (sport, metric, limit):
        return ["ERR ARG"]
    entries = rank_plans(registry, sport, metric, limit)
    return render_rank(sport, metric, entries)


def handle(tokens, engine, registry):
    """Route one token list and report whether the loop should stop."""
    command = tokens[0].upper()
    if command in ("EXIT", "QUIT"):
        return (["ERR ARG"] if len(tokens) != 1 else []), True
    if command == "PLAN":
        return command_plan(tokens, engine), False
    if command == "LOG":
        return command_log(tokens, engine), False
    if command == "ADJUST":
        return command_adjust(tokens, engine), False
    if command == "REPORT":
        return command_report(tokens, registry), False
    if command == "RANK":
        return command_rank(tokens, registry), False
    if command == "UNDO":
        if len(tokens) != 1:
            return ["ERR ARG"], False
        result = engine.journal.undo(registry)
        if result is None:
            return ["ERR EMPTY"], False
        return [f"OK UNDO action={result[0]} id={result[1]}"], False
    return ["ERR SYNTAX"], False


def run():
    """Consume protocol lines until EXIT, QUIT or EOF."""
    registry = Registry()
    journal = JournalLog()
    engine = OperationEngine(registry, journal)
    for raw_line in sys.stdin:
        if not raw_line.strip():
            continue
        tokens = tokenize(raw_line)
        if tokens is None:
            print("ERR SYNTAX")
            continue
        if not tokens:
            continue
        lines, stop = handle(tokens, engine, registry)
        for line in lines:
            print(line)
        if stop:
            break
    return 0


def main():
    """CLI entry point returning the always-successful process status."""
    return run()


if __name__ == "__main__":
    raise SystemExit(main())
