#!/usr/bin/env python3
"""Comparator branch-table router and stdin/stdout protocol loop."""
import sys
from lexer import parse_command, tokenize, valid_id
from metrics import format_report
from ops import OperationEngine
from search import compare_command, filter_command


def report_command(tokens, engine):
    if len(tokens) != 2:
        return ["ERR ARGS"]
    if not valid_id(tokens[1]):
        return ["ERR ID"]
    dataset = engine.registry.get(tokens[1])
    if dataset is None:
        return ["ERR NO_DATASET"]
    return format_report(dataset)


def dispatch(tokens, engine):
    """Return output lines and a boolean stop signal."""
    command = parse_command(tokens[0])
    if command in ("EXIT", "QUIT"):
        return [], True
    if command == "REGISTER":
        return engine.register(tokens), False
    if command == "UPSERT":
        return engine.upsert(tokens), False
    if command == "REMOVE":
        return engine.remove(tokens), False
    if command == "ROLLBACK":
        return engine.rollback(tokens), False
    if command == "COMPARE":
        return compare_command(tokens, engine.registry), False
    if command == "FILTER":
        return filter_command(tokens, engine.registry), False
    if command == "REPORT":
        return report_command(tokens, engine), False
    return ["ERR CMD"], False


def run_stream(stream, out):
    engine = OperationEngine()
    for raw in stream:
        tokens = tokenize(raw.rstrip("\r\n"))
        if not tokens:
            continue
        try:
            lines, stop = dispatch(tokens, engine)
        except Exception:
            lines, stop = ["ERR INTERNAL"], False
        for line in lines:
            out.write(line + "\n")
        if stop:
            break
    return 0


def main():
    return run_stream(sys.stdin, sys.stdout)


if __name__ == "__main__":
    raise SystemExit(main())
