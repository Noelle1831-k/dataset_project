"""Command router and stdin-to-stdout loop for the quest engine."""

import sys

from domain import DomainError
from lexer import (LexError, parse_filters, parse_int, parse_quest_id,
                   parse_targets, tokenize)
from metrics import MetricsCalculator, format_report
from ops import OperationEngine
from search import build_leaderboard, filter_quests

MUTATING = {"REGISTER", "ADVANCE", "COMPLETE", "ROLLBACK"}


def dispatch(engine, command, args):
    if command == "REGISTER":
        if len(args) != 3:
            raise LexError("SYNTAX")
        quest_id = parse_quest_id(args[0])
        reward = parse_int(args[1], 0, 100000)
        targets = parse_targets(args[2])
        return engine.register(quest_id, reward, targets)
    if command == "ADVANCE":
        if len(args) != 3:
            raise LexError("SYNTAX")
        quest_id = parse_quest_id(args[0])
        objective_no = parse_int(args[1], 1, 4)
        amount = parse_int(args[2], 1, 1000)
        return engine.advance(quest_id, objective_no, amount)
    if command == "COMPLETE":
        if len(args) != 1:
            raise LexError("SYNTAX")
        return engine.complete(parse_quest_id(args[0]))
    if command == "ROLLBACK":
        if len(args) != 1:
            raise LexError("SYNTAX")
        return engine.rollback(parse_int(args[0], 1, 100))
    if command == "FILTER":
        if len(args) < 1:
            raise LexError("SYNTAX")
        if engine.registry.is_empty():
            raise DomainError("EMPTY")
        criteria = parse_filters(args)
        return filter_quests(engine.registry.all_quests(), criteria)
    if command == "LEADERBOARD":
        if len(args) != 1:
            raise LexError("SYNTAX")
        count = parse_int(args[0], 1, 10)
        if engine.registry.is_empty():
            raise DomainError("EMPTY")
        return build_leaderboard(engine.registry.all_quests(), count)
    if command == "REPORT":
        if len(args) != 0:
            raise LexError("SYNTAX")
        if engine.registry.is_empty():
            raise DomainError("EMPTY")
        calculator = MetricsCalculator(engine.registry.all_quests(), engine.xp)
        return format_report(calculator)
    raise LexError("COMMAND")


def run_stream(source):
    engine = OperationEngine()
    for raw_line in source:
        line = raw_line.strip()
        if not line:
            continue
        tokens = tokenize(line)
        command = tokens[0].upper()
        if command in ("EXIT", "QUIT"):
            if len(tokens) != 1:
                print("ERR SYNTAX")
                continue
            break
        try:
            for output in dispatch(engine, command, tokens[1:]):
                print(output)
        except (LexError, DomainError) as error:
            print("ERR %s" % error.code)
        except KeyError as error:
            code = error.args[0] if error.args else "STATE"
            print("ERR %s" % str(code).strip("'"))


def main():
    run_stream(sys.stdin)
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
