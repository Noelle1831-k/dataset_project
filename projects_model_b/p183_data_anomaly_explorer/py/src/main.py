"""Command router and stdin-to-stdout event loop."""

import sys

from lexer import LexError, decode_id, lex_line, parse_pairs
from metrics import compute_stats, format_report
from ops import OperationEngine
from search import filter_datasets, rank_datasets


def route(engine, command, args):
    """Dispatch one parsed command and return output lines plus stop flag."""
    if command == "REGISTER":
        return engine.register(args), False
    if command == "UPDATE":
        return engine.update(args), False
    if command == "REMOVE":
        return engine.remove(args), False
    if command == "ROLLBACK":
        return engine.rollback(args), False
    if command == "FILTER":
        return filter_datasets(engine.registry, args), False
    if command == "RANK":
        return rank_datasets(engine.registry, args), False
    if command == "REPORT":
        for key in args:
            if key != "id":
                raise LexError("SYNTAX")
        if "id" not in args:
            raise LexError("BAD_ARG")
        ident = decode_id(args["id"])
        dataset = engine.registry.get(ident)
        if dataset is None:
            return ["ERR NOT_FOUND"], False
        return format_report(dataset, compute_stats(dataset)), False
    return ["ERR SYNTAX"], False


def run(lines):
    """Consume an iterable of protocol lines and emit canonical output."""
    engine = OperationEngine()
    for raw in lines:
        if not raw.strip():
            continue
        try:
            command, fields = lex_line(raw)
            if command in ("EXIT", "QUIT"):
                if fields:
                    print("ERR SYNTAX")
                return 0
            args = parse_pairs(fields)
            output, _stop = route(engine, command, args)
        except LexError as error:
            output = ["ERR " + error.code]
        except (ValueError, KeyError):
            output = ["ERR BAD_ARG"]
        for line in output:
            print(line)
    return 0


def main():
    """Entry point used by the portable Makefile and smoke harness."""
    return run(sys.stdin)


if __name__ == "__main__":
    raise SystemExit(main())
