"""Command router and stdin-to-stdout loop."""
import sys

from lexer import EngineError, parse_line
from journal import JournalLog
from metrics import apply_report
from ops import OperationEngine
from registry import Registry
from search import apply_filter


def dispatch(engine, registry, command, args):
    """Execute one parsed command and return output lines or a stop marker."""
    if command in ("EXIT", "QUIT"):
        if args:
            raise EngineError("BAD_ARG")
        return [], True
    if command == "DEFINE":
        return engine.define(args), False
    if command == "UPDATE":
        return engine.update(args), False
    if command == "REMOVE":
        return engine.remove(args), False
    if command == "FILTER":
        return apply_filter(registry, args), False
    if command == "REPORT":
        return apply_report(registry, args), False
    if command == "ROLLBACK":
        return engine.rollback(args), False
    raise EngineError("UNKNOWN_COMMAND")


def run(input_stream, output_stream):
    """Process every line and recover from per-command errors."""
    registry = Registry()
    engine = OperationEngine(registry, JournalLog())
    for raw in input_stream:
        try:
            command, args = parse_line(raw)
            if command is None:
                continue
            lines, stop = dispatch(engine, registry, command, args)
            for line in lines:
                print(line, file=output_stream)
            if stop:
                break
        except EngineError as failure:
            print("ERR " + failure.code, file=output_stream)
    return 0


def main():
    """CLI entry point."""
    return run(sys.stdin, sys.stdout)


if __name__ == "__main__":
    raise SystemExit(main())
