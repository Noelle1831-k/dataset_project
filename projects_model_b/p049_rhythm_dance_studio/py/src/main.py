"""stdin -> stdout CLI loop with an explicit command dispatch table."""
import sys
from lexer import decode, split_line
from ops import OperationEngine
import metrics

TERMINAL = ("EXIT", "QUIT")


def build_router(engine):
    """Map command tokens to bound engine handlers."""
    return {
        "REGISTER": engine.register,
        "UPDATE": engine.update,
        "REMOVE": engine.remove,
        "ROLLBACK": engine.rollback,
        "FILTER": engine.filter_cmd,
        "LEADERBOARD": engine.leaderboard,
        "REPORT": engine.report,
    }


def run(stream, out):
    """Consume commands until EXIT/QUIT or end of input."""
    engine = OperationEngine()
    router = build_router(engine)
    for raw in stream:
        tokens = split_line(raw)
        if not tokens:
            continue
        ok, code, cmd, args = decode(tokens)
        if not ok:
            out.write("ERR %s\n" % code)
            continue
        if cmd in TERMINAL:
            break
        for line in router[cmd](args):
            out.write(line + "\n")
    out.flush()


def main():
    """Entry point for the stdin/stdout engine."""
    run(sys.stdin, sys.stdout)


if __name__ == "__main__":
    main()
