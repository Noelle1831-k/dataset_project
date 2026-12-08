"""Command router and stdin-to-stdout loop for Racing Challenge."""

import sys

from lexer import LexError, tokenize
from metrics import report
from ops import OperationEngine
from search import leaderboard


def dispatch(engine, name, params):
    """Route one parsed command to its service function."""
    if name == "REGISTER":
        return engine.register(params)
    if name == "TUNE":
        return engine.tune(params)
    if name == "ADVANCE":
        return engine.advance(params)
    if name == "REMOVE":
        return engine.remove(params)
    if name == "ROLLBACK":
        return engine.rollback(params)
    if name == "LEADERBOARD":
        return leaderboard(engine.registry, params)
    if name == "REPORT":
        return report(engine.registry, params, engine.tick)
    raise LexError("UNKNOWN")


def run():
    """Consume protocol lines until EOF or an explicit exit."""
    engine = OperationEngine()
    for raw in sys.stdin:
        line = raw.strip()
        if not line:
            continue
        try:
            name, params = tokenize(line)
            if name in ("EXIT", "QUIT"):
                if params:
                    raise LexError("ARG")
                return 0
            for output in dispatch(engine, name, params):
                print(output)
        except LexError as error:
            print(f"ERR {error.code}")
    return 0


if __name__ == "__main__":
    raise SystemExit(run())
