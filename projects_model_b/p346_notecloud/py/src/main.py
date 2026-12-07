"""NoteCloud CLI router: stdin lines in, canonical lines out."""

import sys

from lexer import ProtocolError, tokenize
from registry import Registry
from journal import Journal
from ops import OperationEngine
from search import evaluate
from metrics import build_report

HANDLERS = ("REGISTER", "ADD", "UPDATE", "REMOVE", "ROLLBACK", "FILTER", "REPORT")


def dispatch(cmd, params, engine):
    """Route one decoded command to its handler module."""
    if cmd == "REGISTER":
        return engine.run_register(params)
    if cmd == "ADD":
        return engine.run_add(params)
    if cmd == "UPDATE":
        return engine.run_update(params)
    if cmd == "REMOVE":
        return engine.run_remove(params)
    if cmd == "ROLLBACK":
        return engine.run_rollback(params)
    if cmd == "FILTER":
        return evaluate(engine.reg, params)
    if cmd == "REPORT":
        return build_report(engine.reg, params)
    raise ProtocolError("UNKNOWN_CMD")


def is_stop(cmd):
    return cmd == "EXIT" or cmd == "QUIT"


def process(raw, engine, sink):
    """Handle a single physical line, appending output lines to sink."""
    line = raw.strip()
    if not line:
        return False
    cmd, params = tokenize(line)
    if is_stop(cmd):
        if params:
            raise ProtocolError("ARGS")
        return True
    sink.extend(dispatch(cmd, params, engine))
    return False


def main():
    """Read until EOF/EXIT and flush every rendered output line."""
    reg = Registry()
    journal = Journal()
    engine = OperationEngine(reg, journal)
    sink = []
    stopped = False
    for raw in sys.stdin:
        if stopped:
            break
        try:
            stopped = process(raw, engine, sink)
        except ProtocolError as err:
            sink.append("ERR " + err.code)
    if sink:
        sys.stdout.write("\n".join(sink) + "\n")
    return 0


if __name__ == "__main__":
    sys.exit(main())
