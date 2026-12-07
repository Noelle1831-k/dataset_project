"""stdin -> stdout command router for the travel planner engine."""
import sys

from domain import DomainError
from lexer import LexError, decode_kv, tokenize
from metrics import apply_report
from ops import (OperationEngine, apply_create, apply_remove, apply_rollback,
                 apply_update)
from search import apply_filter, apply_leaderboard, apply_plan

STOP_WORDS = ("EXIT", "QUIT", "EOF")
ROUTES = {
    "ROUTE": apply_create,
    "UPDATE": apply_update,
    "REMOVE": apply_remove,
    "ROLLBACK": apply_rollback,
    "PLAN": apply_plan,
    "FILTER": apply_filter,
    "LEADERBOARD": apply_leaderboard,
    "REPORT": apply_report,
}


def dispatch(engine, line):
    """Execute one protocol line and return the lines to print."""
    tokens = tokenize(line)
    head = tokens[0]
    if head in STOP_WORDS:
        return None
    handler = ROUTES.get(head)
    if handler is None:
        raise LexError("SYNTAX")
    fields = decode_kv(tokens[1:])
    return handler(engine, fields)


def run(stream):
    """Read lines until EOF, printing deterministic responses."""
    engine = OperationEngine()
    output = sys.stdout
    for raw in stream:
        line = raw.rstrip("\n").rstrip("\r")
        if not line.strip():
            continue
        try:
            lines = dispatch(engine, line)
        except (LexError, DomainError) as err:
            output.write("ERR " + err.code + "\n")
            continue
        except Exception:
            output.write("ERR ARG\n")
            continue
        if lines is None:
            break
        for text in lines:
            output.write(text + "\n")
    output.flush()


def main():
    """Entry point; reads stdin with no external file access."""
    run(sys.stdin)
    return 0


if __name__ == "__main__":
    sys.exit(main())
