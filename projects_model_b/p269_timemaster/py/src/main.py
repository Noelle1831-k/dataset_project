"""TimeMaster command router and deterministic stdin-to-stdout loop."""

import sys

from journal import JournalLog
from lexer import ParseFault, parse_line, require_keys
from metrics import compute_report
from ops import OpFault, OperationEngine
from registry import Registry
from search import filter_tasks


def dispatch(engine, command):
    """Route one parsed command, returning output lines and a stop flag."""
    verb = command.verb
    args = command.args
    if verb == "INIT":
        return [engine.init(args)], False
    if verb == "ADD":
        return [engine.add(args)], False
    if verb == "PROGRESS":
        return [engine.progress(args)], False
    if verb == "REMOVE":
        return [engine.remove(args)], False
    if verb == "ROLLBACK":
        return [engine.rollback(args)], False
    if verb == "FILTER":
        if not engine.registry.initialized:
            raise OpFault("INIT")
        try:
            return filter_tasks(engine.registry, args), False
        except ValueError as fault:
            raise OpFault(str(fault))
    if verb == "REPORT":
        require_keys(args, set())
        if not engine.registry.initialized:
            raise OpFault("INIT")
        return compute_report(engine.registry), False
    if verb in ("EXIT", "QUIT"):
        require_keys(args, set())
        return ["BYE"], True
    raise OpFault("CMD")


def run(stream):
    """Consume lines until EOF or an explicit exit, always returning zero."""
    registry = Registry()
    journal = JournalLog()
    engine = OperationEngine(registry, journal)
    for raw in stream:
        try:
            command = parse_line(raw)
            if command is None:
                continue
            lines, stop = dispatch(engine, command)
            for line in lines:
                print(line)
            if stop:
                break
        except ParseFault as fault:
            print("ERR %s" % fault.code)
        except OpFault as fault:
            print("ERR %s" % fault.code)
        except (ValueError, KeyError):
            print("ERR ARG")
        except Exception:
            print("ERR INTERNAL")
    return 0


if __name__ == "__main__":
    sys.exit(run(sys.stdin))
