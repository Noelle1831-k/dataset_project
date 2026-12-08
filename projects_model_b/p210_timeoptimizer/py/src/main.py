"""Protocol table router and stdin-to-stdout execution loop."""

import sys

from domain import DomainError, ERR_ARG, ERR_COMMAND, ERR_LIMIT
from journal import JournalLog
from lexer import decode_int, parse_line
import metrics
from ops import OperationEngine


def _mutate(engine, journal, action, values):
    """Commit one successful mutation and return its protocol line."""
    if not journal.can_record():
        raise DomainError(ERR_LIMIT)
    if action == "ADD":
        ident = engine.add(values).ident
        extra = ""
    elif action == "UPDATE":
        ident = engine.update(values).ident
        extra = ""
    else:
        task, detached = engine.remove(values)
        ident = task.ident
        extra = " detached={}".format(detached)
    version = journal.record(engine.registry.all_tasks())
    return "OK {} id={}{} version={}".format(action, ident, extra, version)


def dispatch(cmd, values, engine, journal):
    """Return (output_line_or_None, should_stop)."""
    if cmd in ("EXIT", "QUIT"):
        if values:
            raise DomainError(ERR_ARG)
        return None, True
    if cmd in ("ADD", "UPDATE", "REMOVE"):
        return _mutate(engine, journal, cmd, values), False
    if cmd == "SCHEDULE":
        if values:
            raise DomainError(ERR_ARG)
        return metrics.format_plan(engine.schedule()), False
    if cmd == "FILTER":
        return metrics.format_filter(engine.filter(values)), False
    if cmd == "REPORT":
        if values:
            raise DomainError(ERR_ARG)
        return engine.report(journal.version()), False
    if cmd == "ROLLBACK":
        if set(values) != {"version"}:
            raise DomainError(ERR_ARG)
        target = decode_int(values["version"], 0, journal.version())
        if target is None:
            raise DomainError(ERR_ARG)
        if not journal.can_record():
            raise DomainError(ERR_LIMIT)
        version = engine.rollback(target, journal)
        return "ROLLBACK restored={} version={}".format(target, version), False
    raise DomainError(ERR_COMMAND)


def main():
    """Consume the line protocol until EOF or an explicit exit."""
    engine = OperationEngine()
    journal = JournalLog()
    for raw in sys.stdin:
        line = raw.strip()
        if not line:
            continue
        request = parse_line(line)
        if request is None:
            continue
        if request.error:
            print("ERR {}".format(request.error))
            continue
        try:
            output, stop = dispatch(request.cmd, request.values, engine, journal)
            if output is not None:
                print(output)
            if stop:
                break
        except DomainError as exc:
            print("ERR {}".format(exc.code))
        except (ValueError, KeyError, TypeError):
            print("ERR {}".format(ERR_ARG))
    return 0


if __name__ == "__main__":
    sys.exit(main())
