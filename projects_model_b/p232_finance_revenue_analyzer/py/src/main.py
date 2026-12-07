"""Stdin-to-stdout command loop for the finance revenue analyzer."""
import sys

from lexer import LexError, tokenize, check_args
from ops import OperationEngine
from registry import Registry


def handle_command(engine, line):
    """Execute one line and return output plus a termination flag."""
    command, args = tokenize(line)
    if command in ("EXIT", "QUIT"):
        check_args(args, ())
        return [], True
    if command == "REPORT":
        check_args(args, ())
    return engine.execute(command, args), False


def run_stream(stream):
    """Process commands until EOF or an explicit exit token."""
    engine = OperationEngine(Registry())
    stop = False
    for raw in stream:
        line = raw.strip()
        if not line:
            continue
        try:
            outputs, stop = handle_command(engine, line)
        except LexError as error:
            print(f"ERR {error.code}")
            continue
        for output in outputs:
            print(output)
        if stop:
            break
    return 0


def main():
    """Convenience entry point preserving exit code zero."""
    return run_stream(sys.stdin)


if __name__ == "__main__":
    raise SystemExit(main())
