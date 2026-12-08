"""Table-driven stdin/stdout router for Music Blendr."""

import sys

from lexer import parse_line
from ops import OperationEngine


def build_routes(engine):
    """Map protocol verbs to bound operation methods."""
    return {
        "LOAD": engine.load,
        "UPDATE": engine.update,
        "REMOVE": engine.remove,
        "BLEND": engine.blend,
        "ROLLBACK": engine.rollback,
        "INSPECT": engine.inspect,
        "LEADERBOARD": engine.leaderboard,
    }


def run():
    engine = OperationEngine()
    routes = build_routes(engine)
    for raw_line in sys.stdin:
        command, args, error = parse_line(raw_line)
        if error is not None:
            print("ERR " + error)
            continue
        if command == "STOP":
            break
        if command is None:
            continue
        for line in routes[command](args):
            print(line)
    return 0


if __name__ == "__main__":
    sys.exit(run())
