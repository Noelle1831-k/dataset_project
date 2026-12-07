"""Ninja Duel CLI: command table router and stdin-to-stdout loop."""
import sys

from lexer import LexError, parse_pairs, tokenize
from metrics import MetricsCalculator
from ops import OperationEngine
from search import run_board, run_filter

EXIT_WORDS = ("EXIT", "QUIT")
COMMANDS = ("REGISTER", "DUEL", "ACT", "ROLLBACK", "FILTER", "LEADERBOARD", "REPORT")


def dispatch(engine: OperationEngine, metrics: MetricsCalculator,
             command: str, pairs: dict) -> list:
    """Route one known command to its module-level handler."""
    if command == "REGISTER":
        return engine.register(pairs)
    if command == "DUEL":
        return engine.duel(pairs)
    if command == "ACT":
        return engine.act(pairs)
    if command == "ROLLBACK":
        return engine.rollback(pairs)
    if command == "FILTER":
        return run_filter(engine.registry, pairs)
    if command == "LEADERBOARD":
        return run_board(engine.registry, pairs)
    return metrics.report(engine.registry, pairs)


def run(lines) -> int:
    engine = OperationEngine()
    metrics = MetricsCalculator()
    for raw in lines:
        line = raw.rstrip("\n").rstrip("\r")
        if not line.strip():
            continue
        try:
            tokens = tokenize(line.strip())
            command = tokens[0].upper()
            if command in EXIT_WORDS:
                break
            if command not in COMMANDS:
                output = ["ERR SYNTAX"]
            else:
                output = dispatch(engine, metrics, command, parse_pairs(tokens[1:]))
        except LexError as err:
            output = ["ERR " + err.code]
        except Exception:
            output = ["ERR ARG"]
        for item in output:
            print(item)
    return 0


def main() -> int:
    return run(sys.stdin)


if __name__ == "__main__":
    sys.exit(main())
