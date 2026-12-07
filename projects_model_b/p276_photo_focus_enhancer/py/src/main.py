"""Table-driven command router and stdin -> stdout engine loop."""

import sys

from journal import JournalLog
from lexer import decode_command
from ops import OperationEngine
from registry import Registry

ROUTES = {
    "REGISTER": "op_register",
    "FEED": "op_feed",
    "ENHANCE": "op_enhance",
    "METRICS": "op_metrics",
    "FILTER": "op_filter",
    "ROLLBACK": "op_rollback",
    "INSPECT": "op_inspect",
}


def dispatch(engine, command, args):
    """Resolve a decoded command to its bound engine method."""
    handler_name = ROUTES.get(command)
    if handler_name is None:
        return ("ERR UNKNOWN_CMD", False)
    handler = getattr(engine, handler_name)
    return handler(args)


def run(stream):
    """Consume protocol lines until EXIT, QUIT or EOF."""
    registry = Registry()
    journal = JournalLog()
    engine = OperationEngine(registry, journal)
    for raw in stream:
        line = raw.strip()
        if not line:
            continue
        command, args, error = decode_command(line)
        if error is not None:
            print("ERR %s" % error)
            continue
        if command == "EXIT":
            return 0
        reply, stop = dispatch(engine, command, args)
        print(reply)
        if stop:
            return 0
    return 0


def main():
    """Process entry point returning the exit code."""
    return run(sys.stdin)


if __name__ == "__main__":
    sys.exit(main())
