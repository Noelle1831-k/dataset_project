"""SmartNews stdin/stdout command router."""

import sys

from lexer import CliError, ensure_keys, parse_line
from ops import OperationEngine

ROUTES = {
    "REGISTER": OperationEngine.register,
    "UPDATE": OperationEngine.update,
    "REMOVE": OperationEngine.remove,
    "PREF": OperationEngine.pref,
    "RECOMMEND": OperationEngine.recommend,
    "FILTER": OperationEngine.filter,
    "INSPECT": OperationEngine.inspect,
    "REPORT": OperationEngine.report,
    "ROLLBACK": OperationEngine.rollback,
}
STOP_COMMANDS = ("EXIT", "QUIT", "EOF")


def run(stream):
    """Consume a line protocol stream and write canonical responses."""
    engine = OperationEngine()
    for raw in stream:
        try:
            command, fields = parse_line(raw)
            if command is None:
                continue
            if command in STOP_COMMANDS:
                ensure_keys(fields, set(), ())
                break
            handler = ROUTES.get(command)
            if handler is None:
                raise CliError("SYNTAX")
            lines = handler(engine, fields)
            sys.stdout.write("\n".join(lines) + "\n")
        except CliError as error:
            sys.stdout.write("ERR " + error.code + "\n")
    return 0


def main():
    """Entry point used by the language gate."""
    return run(sys.stdin)


if __name__ == "__main__":
    raise SystemExit(main())
