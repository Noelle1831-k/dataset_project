"""Line-oriented command router and stdin/stdout engine."""

import sys

from journal import JournalLog
from lexer import CliError, fail, tokenize
from ops import OperationEngine
from registry import Registry
from search import filter_nodes, impact


def render_error(error):
    """Render one recoverable error without trailing whitespace."""
    if error.detail:
        return "ERR {} {}".format(error.code, error.detail)
    return "ERR " + error.code


def dispatch(command, args, engine, registry):
    """Route one command to its owning module."""
    if command == "REGISTER":
        return engine.register(args)
    if command == "UPDATE":
        return engine.update(args)
    if command == "REMOVE":
        return engine.remove(args)
    if command == "IMPACT":
        return impact(registry, args)
    if command == "FILTER":
        return filter_nodes(registry, args)
    if command == "ROLLBACK":
        return engine.rollback(args)
    fail("UNKNOWN_CMD", command)


def run(lines, out):
    """Consume protocol lines, always recovering from CliError."""
    registry = Registry()
    journal = JournalLog()
    engine = OperationEngine(registry, journal)
    for raw in lines:
        tokens = tokenize(raw)
        if not tokens:
            continue
        command = tokens[0]
        args = tokens[1:]
        if command in ("EXIT", "QUIT"):
            if args:
                out.write("ERR ARGS " + command + "\n")
                continue
            break
        try:
            for line in dispatch(command, args, engine, registry):
                out.write(line + "\n")
        except CliError as error:
            out.write(render_error(error) + "\n")
    return 0


def main():
    """Program entry point."""
    return run(sys.stdin, sys.stdout)


if __name__ == "__main__":
    raise SystemExit(main())
