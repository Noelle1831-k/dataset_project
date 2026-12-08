"""Branch command router and stdin -> stdout engine loop."""

import sys

from lexer import tokenize
from ops import (
    FILTER_SCHEMA,
    INSPECT_SCHEMA,
    RANK_SCHEMA,
    OperationEngine,
    decode_request,
)
from search import apply_filter, apply_rank
from metrics import inspect_lines, report_lines


def handle(engine, verb, fields):
    """Resolve one request into (output lines, stop flag)."""
    if verb == "EXIT" or verb == "QUIT":
        return [], True
    lines, handled = engine.apply(verb, fields)
    if handled:
        return lines, False
    if verb == "FILTER":
        values, err = decode_request(fields, FILTER_SCHEMA, ())
        if err is not None:
            return ["ERR " + err], False
        return apply_filter(engine.registry, values), False
    if verb == "RANK":
        values, err = decode_request(fields, RANK_SCHEMA, ())
        if err is not None:
            return ["ERR " + err], False
        return apply_rank(engine.registry, values), False
    if verb == "INSPECT":
        values, err = decode_request(fields, INSPECT_SCHEMA, ("id",))
        if err is not None:
            return ["ERR " + err], False
        return inspect_lines(engine.registry, values["id"]), False
    if verb == "REPORT":
        if fields:
            return ["ERR BAD_KEY"], False
        return report_lines(engine.registry), False
    return ["ERR UNKNOWN_CMD"], False


def run(lines):
    """Drive the protocol over an iterable of raw input lines."""
    engine = OperationEngine()
    for raw in lines:
        if not raw.strip():
            continue
        verb, fields, err = tokenize(raw)
        if err is not None:
            print("ERR " + err)
            continue
        output, stop = handle(engine, verb, fields)
        for line in output:
            print(line)
        if stop:
            break
    return 0


def main():
    """Entry point reading standard input until EOF."""
    return run(sys.stdin)


if __name__ == "__main__":
    raise SystemExit(main())
