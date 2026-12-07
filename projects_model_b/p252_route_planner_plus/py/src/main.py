"""stdin-to-stdout command router and resilient protocol loop."""

import sys
from lexer import CliError, partition, tokenize
from registry import RouteRegistry
from journal import JournalLog
from ops import OperationEngine


def process(engine, raw):
    """Dispatch one non-empty line, returning (text, should_stop)."""
    tokens = tokenize(raw)
    command = tokens[0].upper()
    if command in ("EXIT", "QUIT"):
        if len(tokens) != 1:
            raise CliError("SYNTAX")
        return "BYE", True
    positionals, fields = partition(tokens[1:])
    if command == "REGISTER":
        return engine.register(positionals, fields), False
    if command == "UPDATE":
        return engine.update(positionals, fields), False
    if command == "REMOVE":
        return engine.remove(positionals, fields), False
    if command == "INSPECT":
        return engine.inspect(positionals, fields), False
    if command == "PLAN":
        return engine.plan(positionals, fields), False
    if command == "ROLLBACK":
        return engine.rollback(positionals, fields), False
    if command == "REPORT":
        return engine.report(positionals, fields), False
    raise CliError("UNKNOWN_CMD")


def run(stream):
    """Read until EOF or an explicit exit request."""
    engine = OperationEngine(RouteRegistry(), JournalLog())
    for raw in stream:
        if not raw.strip():
            continue
        try:
            text, stop = process(engine, raw)
        except CliError as error:
            print("ERR " + error.code)
            continue
        print(text)
        if stop:
            break
    return 0


if __name__ == "__main__":
    sys.exit(run(sys.stdin))
