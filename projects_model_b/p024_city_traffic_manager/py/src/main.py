"""Table-driven stdin/stdout command router for the traffic manager."""

import sys

from domain import DomainError
from lexer import LexError, tokenize
from metrics import handle_report
from ops import OperationEngine
from search import handle_filter


def run_line(engine, line):
    """Process one trimmed input line and return (lines, should_stop)."""
    stripped = line.strip()
    if not stripped:
        return [], False
    upper = stripped.upper()
    if upper in ("EXIT", "QUIT"):
        return ["BYE"], True
    try:
        verb, fields = tokenize(stripped)
        if verb == "FILTER":
            return handle_filter(engine.registry, fields), False
        if verb == "REPORT":
            return handle_report(engine.registry, engine.journal, fields), False
        return engine.apply(verb, fields), False
    except LexError as error:
        return ["ERR " + error.code], False
    except DomainError as error:
        return ["ERR " + error.code], False


def main():
    """Read commands until EOF or an explicit EXIT/QUIT."""
    engine = OperationEngine()
    for line in sys.stdin:
        lines, should_stop = run_line(engine, line)
        for output in lines:
            print(output)
        if should_stop:
            break
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
