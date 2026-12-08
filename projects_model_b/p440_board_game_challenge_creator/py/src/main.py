"""Command table router and the stdin -> stdout protocol loop."""
import sys

from lexer import tokenize
from ops import OperationEngine
import search

ROUTES = {
    "CREATE": lambda engine, pairs: engine.create(pairs),
    "CONFIG": lambda engine, pairs: engine.config(pairs),
    "MISSION": lambda engine, pairs: engine.mission(pairs),
    "SCORE": lambda engine, pairs: engine.score(pairs),
    "FILTER": lambda engine, pairs: search.filter_command(engine.registry, pairs),
    "LEADERBOARD": lambda engine, pairs: search.leaderboard_command(engine.registry, pairs),
    "ROLLBACK": lambda engine, pairs: engine.rollback(pairs),
}


def dispatch(engine, cmd, pairs):
    """Route one decoded command; unknown verbs fail without raising."""
    handler = ROUTES.get(cmd)
    if handler is None:
        return ["ERR UNKNOWN_CMD"]
    return handler(engine, pairs)


def run(stream):
    """Consume lines until EOF or an explicit exit verb."""
    engine = OperationEngine()
    while True:
        raw = stream.readline()
        if raw == "":
            break
        line = tokenize(raw)
        if not line.ok:
            if line.code != "EMPTY":
                print("ERR " + line.code)
            continue
        if line.cmd in ("EXIT", "QUIT"):
            break
        for rendered in dispatch(engine, line.cmd, line.pairs):
            print(rendered)
    return 0


if __name__ == "__main__":
    sys.exit(run(sys.stdin))
