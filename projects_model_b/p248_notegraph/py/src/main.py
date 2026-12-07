"""stdin-to-stdout command router for the NoteGraph mind-map engine."""

import sys
from lexer import CliError, parse_line
from metrics import render_report
from ops import OperationEngine
from search import filter_nodes


def dispatch(engine, command, args):
    """Route one parsed command to its owning module."""
    if command in ("EXIT", "QUIT"):
        if args:
            raise CliError("SYNTAX")
        return [], True
    if command == "ADD":
        return engine.add(args), False
    if command == "LINK":
        return engine.link(args), False
    if command == "UPDATE":
        return engine.update(args), False
    if command == "REMOVE":
        return engine.remove(args), False
    if command == "ROLLBACK":
        return engine.rollback(args), False
    if command == "FILTER":
        return filter_nodes(engine.registry, args), False
    if command == "REPORT":
        return render_report(engine.registry, args), False
    raise CliError("UNKNOWN_CMD")


def run(lines):
    """Process an iterable of input lines and yield output lines."""
    engine = OperationEngine()
    for raw in lines:
        try:
            parsed = parse_line(raw)
            if parsed is None:
                continue
            command, args = parsed
            output, stop = dispatch(engine, command, args)
            for line in output:
                yield line
            if stop:
                return
        except CliError as error:
            yield "ERR " + error.code
        except Exception:
            yield "ERR INTERNAL"


def main():
    """Read stdin and write all command results to stdout."""
    for line in run(sys.stdin):
        print(line)
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
