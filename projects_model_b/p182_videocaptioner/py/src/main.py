"""VideoCaptioner stdin/stdout command loop and explicit route table."""

import sys

from lexer import InputError, parse_line
from ops import OperationEngine

ROUTES = {
    "REGISTER": OperationEngine.register,
    "CAPTION": OperationEngine.caption,
    "UPDATE": OperationEngine.update,
    "REMOVE": OperationEngine.remove,
    "ROLLBACK": OperationEngine.rollback,
    "FILTER": OperationEngine.filter,
    "REPORT": OperationEngine.report,
}


def process_line(engine, raw):
    """Run one line and return (output lines, stop flag)."""
    parsed = parse_line(raw)
    if parsed is None:
        return [], False
    command, pairs = parsed
    if command in ("EXIT", "QUIT"):
        if pairs:
            raise InputError("ARG")
        return [], True
    handler = ROUTES.get(command)
    if handler is None:
        raise InputError("UNKNOWN")
    return handler(engine, pairs), False


def main():
    """Consume stdin until EOF or an explicit exit command."""
    engine = OperationEngine()
    for raw in sys.stdin:
        stop = False
        try:
            lines, stop = process_line(engine, raw)
            for line in lines:
                print(line)
        except InputError as error:
            print(f"ERR {error.code}")
        except Exception:
            print("ERR STATE")
        if stop:
            break
    return 0


if __name__ == "__main__":
    sys.exit(main())
