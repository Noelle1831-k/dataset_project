"""stdin -> stdout command loop."""

import sys

import lexer
from ops import OperationEngine


def dispatch(engine, line):
    """Translate one raw line into response lines and a stop flag."""
    command, fields, err = lexer.parse_line(line)
    if err:
        return ["ERR " + err], False
    if not command:
        return [], False
    if command == "EXIT":
        return ["OK BYE"], True
    try:
        return engine.execute(command, fields), False
    except Exception:
        return ["ERR ARG"], False


def run():
    engine = OperationEngine()
    for raw in sys.stdin:
        lines, stop = dispatch(engine, raw.rstrip("\n"))
        for line in lines:
            print(line)
        if stop:
            return 0
    return 0


if __name__ == "__main__":
    sys.exit(run())
