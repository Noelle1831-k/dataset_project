"""Command router and stdin-to-stdout protocol loop."""

import sys

from domain import MAX_SYMPTOMS
from journal import MAX_JOURNAL
from lexer import bounded_int, expect_args, tokenize, valid_identifier
from metrics import report_all, report_condition
from ops import OperationEngine
from search import render_filter


def emit_error(code):
    print("ERR " + code)


def handle(engine, parsed):
    """Dispatch one parsed command and return False only on termination."""
    command = parsed.command
    if command in ("EXIT", "QUIT", "EOF"):
        if parsed.count() == 1:
            return False
        emit_error("SYNTAX")
        return True
    if command == "REGISTER":
        if not expect_args(parsed, 4):
            emit_error("SYNTAX")
        elif not valid_identifier(parsed.arg(1), 16) or not valid_identifier(parsed.arg(2), 24):
            emit_error("ARG")
        elif bounded_int(parsed.arg(3), 1, 10) is None or bounded_int(parsed.arg(4), 0, 3650) is None:
            emit_error("RANGE")
        else:
            _, lines = engine.register(
                parsed.arg(1),
                parsed.arg(2),
                bounded_int(parsed.arg(3), 1, 10),
                bounded_int(parsed.arg(4), 0, 3650),
            )
            for line in lines:
                print(line)
    elif command == "UPDATE":
        if not expect_args(parsed, 3):
            emit_error("SYNTAX")
        elif not valid_identifier(parsed.arg(1), 16):
            emit_error("ARG")
        elif bounded_int(parsed.arg(2), 1, 10) is None or bounded_int(parsed.arg(3), 0, 3650) is None:
            emit_error("RANGE")
        else:
            _, lines = engine.update(
                parsed.arg(1),
                bounded_int(parsed.arg(2), 1, 10),
                bounded_int(parsed.arg(3), 0, 3650),
            )
            for line in lines:
                print(line)
    elif command == "LOG":
        if not expect_args(parsed, 4):
            emit_error("SYNTAX")
        elif not valid_identifier(parsed.arg(1), 16) or not valid_identifier(parsed.arg(2), 16):
            emit_error("ARG")
        elif bounded_int(parsed.arg(3), 1, 10) is None or bounded_int(parsed.arg(4), 0, 1440) is None:
            emit_error("RANGE")
        else:
            _, lines = engine.log(
                parsed.arg(1),
                parsed.arg(2),
                bounded_int(parsed.arg(3), 1, 10),
                bounded_int(parsed.arg(4), 0, 1440),
            )
            for line in lines:
                print(line)
    elif command == "REMOVE":
        if not expect_args(parsed, 1):
            emit_error("SYNTAX")
        elif not valid_identifier(parsed.arg(1), 16):
            emit_error("ARG")
        else:
            _, lines = engine.remove(parsed.arg(1))
            for line in lines:
                print(line)
    elif command == "ROLLBACK":
        steps = bounded_int(parsed.arg(1), 1, MAX_JOURNAL) if expect_args(parsed, 1) else None
        if not expect_args(parsed, 1):
            emit_error("SYNTAX")
        elif steps is None:
            emit_error("ARG")
        else:
            _, lines = engine.rollback(steps)
            for line in lines:
                print(line)
    elif command == "FILTER":
        if not expect_args(parsed, 2):
            emit_error("SYNTAX")
        else:
            low_severity = bounded_int(parsed.arg(1), 0, 10)
            low_duration = bounded_int(parsed.arg(2), 0, 3650)
            if low_severity is None or low_duration is None:
                emit_error("ARG")
            else:
                for line in render_filter(engine.registry.all_records(), low_severity, low_duration):
                    print(line)
    elif command == "REPORT":
        if not expect_args(parsed, 1):
            emit_error("SYNTAX")
        elif parsed.arg(1).upper() == "ALL":
            for line in report_all(engine.registry):
                print(line)
        elif not valid_identifier(parsed.arg(1), 16):
            emit_error("ARG")
        else:
            record = engine.registry.get(parsed.arg(1))
            if record is None:
                emit_error("NOT_FOUND")
            else:
                for line in report_condition(record):
                    print(line)
    else:
        emit_error("UNKNOWN_COMMAND")
    return True


def main():
    engine = OperationEngine()
    for raw in sys.stdin:
        parsed = tokenize(raw)
        if parsed is None:
            continue
        if not handle(engine, parsed):
            break
    return 0


if __name__ == "__main__":
    sys.exit(main())
