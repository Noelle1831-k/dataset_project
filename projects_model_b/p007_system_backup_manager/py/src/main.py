"""Command router and stdin-to-stdout line protocol loop."""

import sys

from lexer import LexError, split_args, tokenize
from metrics import compute_metrics, render_report, render_rows
from ops import OperationEngine
from registry import Registry
from journal import JournalLog
from search import parse_filter, select_rows


def dispatch(engine, verb, raw_args):
    """Route one tokenised line; returns a list of output lines."""
    if verb == "REGISTER":
        return [engine.register(split_args(raw_args))]
    if verb == "UPDATE":
        return [engine.update(split_args(raw_args))]
    if verb == "REMOVE":
        return [engine.remove(split_args(raw_args))]
    if verb == "RESTORE":
        return [engine.restore(split_args(raw_args))]
    if verb == "ROLLBACK":
        return [engine.rollback(split_args(raw_args))]
    if verb == "FILTER":
        criteria = parse_filter(split_args(raw_args))
        rows = select_rows(engine.registry.all_items(), criteria)
        return render_rows(rows)
    if verb == "REPORT":
        args = split_args(raw_args)
        if args:
            raise LexError("UNKNOWN_ARG")
        return [render_report(compute_metrics(engine.registry.all_items()))]
    raise LexError("UNKNOWN_CMD")


def run(lines):
    """Consume command lines and yield every response line."""
    engine = OperationEngine(Registry(), JournalLog())
    for line in lines:
        stripped = line.strip()
        if not stripped:
            continue
        token = tokenize(stripped)
        verb, raw_args = token
        if verb in ("EXIT", "QUIT"):
            break
        try:
            output = dispatch(engine, verb, raw_args)
        except LexError as error:
            print("ERR %s" % error.code)
            continue
        for row in output:
            print(row)


def main():
    """Entry point: read the whole of stdin, always exit zero."""
    run(sys.stdin.read().splitlines())
    return 0


if __name__ == "__main__":
    sys.exit(main())
