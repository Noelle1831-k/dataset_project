"""Table-style command router and stdin-to-stdout engine loop."""

import sys

from journal import JournalLog
from lexer import CommandError, parse_line
from ops import OperationEngine
from registry import Registry


def dispatch(engine, line):
    """Route one raw line and return (rendered lines, stop flag)."""
    parsed = parse_line(line)
    command, args = parsed
    if command in ("EXIT", "QUIT"):
        return [], True
    handlers = {
        "REGISTER": engine.register,
        "UPDATE": engine.update,
        "REMOVE": engine.remove,
        "ROLLBACK": engine.rollback,
        "SEARCH": engine.search,
        "REPORT": engine.report,
        "INSPECT": engine.inspect,
    }
    handler = handlers.get(command)
    if handler is None:
        raise CommandError("SYNTAX")
    return handler(args), False


def run(stdin, stdout):
    """Consume lines until EOF or an explicit termination command."""
    engine = OperationEngine(Registry(), JournalLog())
    for raw in stdin:
        line = raw.strip()
        if not line:
            continue
        try:
            lines, stop = dispatch(engine, line)
        except CommandError as error:
            lines, stop = ["ERR %s" % error.code], False
        for rendered in lines:
            stdout.write(rendered + "\n")
        if stop:
            break
    return 0


def main():
    """CLI entry point with deterministic process status."""
    return run(sys.stdin, sys.stdout)


if __name__ == "__main__":
    raise SystemExit(main())
