"""FitBuddy stdin-to-stdout command router."""

import sys

from domain import InputError
from lexer import require_argc, tokenize
from metrics import MetricsCalculator
from ops import OperationEngine
from search import filter_catalog, leaderboard


def execute(engine, metrics, tokens):
    """Dispatch one tokenized command and return its output lines."""
    command = tokens[0].upper()
    if command == "REGISTER":
        require_argc(tokens, 5, "REGISTER uid goal level equip")
        return engine.register(tokens[1], tokens[2], tokens[3], tokens[4])
    if command == "LOG":
        require_argc(tokens, 5, "LOG uid exercise minutes rpe")
        return engine.log(tokens[1], tokens[2], tokens[3], tokens[4])
    if command == "PLAN":
        require_argc(tokens, 2, "PLAN uid")
        return engine.plan(tokens[1])
    if command == "FILTER":
        require_argc(tokens, 4, "FILTER goal level equip")
        return filter_catalog(tokens[1], tokens[2], tokens[3])
    if command == "REPORT":
        require_argc(tokens, 2, "REPORT uid")
        return metrics.report(engine.registry, tokens[1])
    if command == "LEADERBOARD":
        require_argc(tokens, 2, "LEADERBOARD k")
        return leaderboard(engine.registry, tokens[1])
    if command == "ROLLBACK":
        require_argc(tokens, 2, "ROLLBACK n")
        from lexer import decode_int

        count = decode_int(tokens[1], "n", 1, 50)
        return ["OK ROLLBACK " + str(engine.journal.rollback(engine.registry, count))]
    raise InputError("SYNTAX", command)


def main():
    """Drive the stateful protocol until EOF or an explicit exit."""
    engine = OperationEngine()
    metrics = MetricsCalculator()
    while True:
        line = sys.stdin.readline()
        if not line:
            break
        tokens = tokenize(line)
        if not tokens:
            continue
        command = tokens[0].upper()
        if command in ("EXIT", "QUIT"):
            if len(tokens) != 1:
                print("ERR SYNTAX")
                continue
            break
        try:
            for output in execute(engine, metrics, tokens):
                print(output)
        except InputError as error:
            print("ERR " + error.code)
        except Exception:
            print("ERR SYNTAX")


if __name__ == "__main__":
    main()
