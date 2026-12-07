"""stdin/stdout command router for TeamBuilderX."""

import sys

from lexer import InputError, tokenize
from ops import OperationEngine

STOP = ("EXIT", "QUIT")


def route(engine, line):
    """Process one protocol line and return an output line or None."""
    tokens = tokenize(line)
    if not tokens:
        return None
    command = tokens[0]
    args = tokens[1:]
    if command in STOP:
        if args:
            raise InputError("BAD_SYNTAX")
        return "__STOP__"
    if command not in ("SIGN", "TRAIN", "TRADE", "MATCH", "ROLLBACK", "REPORT"):
        raise InputError("UNKNOWN")
    return engine.dispatch(command, args)


def execute(stream):
    """Consume commands until EXIT, QUIT, or EOF, printing deterministic lines."""
    engine = OperationEngine()
    for raw in stream:
        try:
            result = route(engine, raw)
            if result == "__STOP__":
                return 0
            if result is not None:
                print(result)
        except InputError as error:
            print("ERR {}".format(error.code))
        except Exception:
            print("ERR BAD_SYNTAX")
    return 0


def main():
    """Run the CLI against standard input."""
    return execute(sys.stdin)


if __name__ == "__main__":
    raise SystemExit(main())
