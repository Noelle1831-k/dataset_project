"""Command router and stdin-to-stdout loop for TimePlanPlus."""
import sys

from journal import JournalLog
from lexer import tokenize
from metrics import report
from ops import OperationEngine
from registry import Registry
from search import query


def dispatch(engine, command, pairs):
    """Route one parsed command to its owning module."""
    if command == "TASK":
        return engine.task(pairs)
    if command == "SLOT":
        return engine.slot(pairs)
    if command == "PROGRESS":
        return engine.progress(pairs)
    if command == "HABIT":
        return engine.habit(pairs)
    if command == "ROLLBACK":
        return engine.rollback(pairs)
    if command == "QUERY":
        return query(engine.registry, pairs)
    if command == "REPORT":
        return ["ERR SYNTAX"] if pairs else report(engine.registry)
    return ["ERR COMMAND"]


def run():
    """Consume lines until EXIT, QUIT, or EOF."""
    registry = Registry()
    engine = OperationEngine(registry, JournalLog())
    for raw in sys.stdin:
        line = raw.strip()
        if not line:
            continue
        parts = line.split(maxsplit=1)
        command = parts[0]
        if command in ("EXIT", "QUIT"):
            if len(parts) != 1:
                print("ERR SYNTAX")
                continue
            return 0
        pairs = tokenize(parts[1] if len(parts) == 2 else "")
        if pairs is None:
            print("ERR SYNTAX")
            continue
        try:
            for output in dispatch(engine, command, pairs):
                print(output)
        except (ValueError, TypeError):
            print("ERR BAD_ARG")
    return 0


if __name__ == "__main__":
    raise SystemExit(run())
