"""Command router and the stdin-to-stdout planning CLI loop."""
import sys

from journal import JournalLog
from lexer import LexError, tokenize
from ops import Planner
from registry import Registry


def bootstrap():
    """Create an empty planner context."""
    registry = Registry()
    journal = JournalLog()
    return Planner(registry, journal)


def run_stream(lines, out):
    """Consume protocol lines, printing results until EXIT/QUIT/EOF."""
    planner = bootstrap()
    for raw in lines:
        if not raw.strip():
            continue
        try:
            cmd, pairs = tokenize(raw)
            if cmd in ("EXIT", "QUIT"):
                break
            for line in planner.dispatch(cmd, pairs):
                out.write(line + "\n")
        except LexError as err:
            out.write("ERR %s\n" % err.code)
    return 0


def main():
    """Read all stdin eagerly (deterministic) and emit to stdout."""
    return run_stream(sys.stdin.read().splitlines(), sys.stdout)


if __name__ == "__main__":
    raise SystemExit(main())
