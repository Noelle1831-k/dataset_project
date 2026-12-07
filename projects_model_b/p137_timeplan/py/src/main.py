"""Command router and stdin/stdout loop for the TimePlan engine."""
import sys
from lexer import parse_fields, split_line
from registry import Registry
from journal import JournalLog
from ops import OperationEngine
import metrics

COMMANDS = ("REGISTER", "UPDATE", "PLAN", "LOG", "REMOVE", "FILTER", "ROLLBACK",
            "REPORT", "EXIT", "QUIT")


def handle(engine, parts):
    """Route one tokenized line; return (output_lines, should_stop)."""
    command = parts[0].upper()
    if command in ("EXIT", "QUIT"):
        return ([], True)
    if command not in COMMANDS:
        return (["ERR CMD"], False)
    if command == "REPORT":
        if len(parts) != 1:
            return (["ERR SYNTAX"], False)
        stats = metrics.analyze(engine.registry)
        return (metrics.render(stats), False)
    fields = parse_fields(parts[1:])
    if fields is None:
        return (["ERR SYNTAX"], False)
    handlers = {
        "REGISTER": engine.register,
        "UPDATE": engine.update,
        "PLAN": engine.plan,
        "LOG": engine.log,
        "REMOVE": engine.remove,
        "FILTER": engine.filter,
        "ROLLBACK": engine.rollback,
    }
    return (handlers[command](fields), False)


def main():
    """Consume protocol lines until EXIT, QUIT or EOF."""
    registry = Registry()
    journal = JournalLog()
    engine = OperationEngine(registry, journal)
    for line in sys.stdin:
        parts = split_line(line)
        if len(parts) == 0:
            continue
        lines, stop = handle(engine, parts)
        for output in lines:
            print(output)
        if stop:
            break
    return 0


if __name__ == "__main__":
    sys.exit(main())
