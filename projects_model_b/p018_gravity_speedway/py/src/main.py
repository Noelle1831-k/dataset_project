"""Gravity Speedway stdin-to-stdout command router."""
import sys

from lexer import decode_fields, tokenize_line
from ops import OperationEngine


COMMAND_METHODS = {
    "REGISTER": "register",
    "RUN": "run",
    "TUNE": "tune",
    "ROLLBACK": "rollback",
    "FILTER": "filter",
    "LEADERBOARD": "leaderboard",
}


def dispatch(engine, command, fields):
    """Route a known command name to its operation method."""
    method_name = COMMAND_METHODS.get(command)
    if method_name is None:
        return ["ERR UNKNOWN_CMD"]
    method = getattr(engine, method_name)
    return method(fields)


def run_cli():
    """Read command lines until EOF or EXIT/QUIT and emit canonical lines."""
    engine = OperationEngine()
    for raw_line in sys.stdin:
        line = raw_line.strip()
        if not line or line.startswith("#"):
            continue
        tokens = tokenize_line(line)
        command = tokens[0].upper()
        if command in ("EXIT", "QUIT"):
            if len(tokens) != 1:
                print("ERR BAD_ARG")
                continue
            break
        fields, error = decode_fields(tokens[1:])
        if error is not None:
            print(error)
            continue
        for output_line in dispatch(engine, command, fields):
            print(output_line)
    return 0


if __name__ == "__main__":
    sys.exit(run_cli())
