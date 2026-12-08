"""Command router and stdin-to-stdout loop for the dungeon workbench."""

import sys

from journal import Journal
from lexer import LexError, parse_command
from metrics import report
from ops import EngineError, OperationEngine
from registry import Registry
from search import query


def error_line(error):
    """Translate a lexical or engine exception into one protocol line."""
    if isinstance(error, EngineError):
        return error.line
    if error.code == "ARG":
        return "ERR ARG field={}".format(error.field)
    if error.code == "UNKNOWN":
        return "ERR UNKNOWN cmd={}".format(error.field)
    return "ERR SYNTAX"


def dispatch(command, fields, engine):
    """Route one validated command to the stateful or reporting layer."""
    if command == "INIT":
        return engine.init(fields)
    if command == "PLACE":
        return engine.place(fields)
    if command == "LINK":
        return engine.link(fields)
    if command == "REMOVE":
        return engine.remove(fields)
    if command == "ROLLBACK":
        return engine.rollback(fields)
    if command == "QUERY":
        engine.ensure_active()
        return query(engine.registry, fields)
    if command == "REPORT":
        engine.ensure_active()
        return report(engine.registry)
    return []


def run(stream):
    """Consume lines until EOF or an explicit EXIT/QUIT token."""
    registry = Registry()
    journal = Journal()
    engine = OperationEngine(registry, journal)
    for raw_line in stream:
        try:
            parsed = parse_command(raw_line)
            if parsed is None:
                continue
            command, fields = parsed
            if command in ("EXIT", "QUIT"):
                break
            for line in dispatch(command, fields, engine):
                print(line)
        except (LexError, EngineError) as error:
            print(error_line(error))
        except Exception:
            print("ERR SYNTAX")
    return 0


if __name__ == "__main__":
    sys.exit(run(sys.stdin))
