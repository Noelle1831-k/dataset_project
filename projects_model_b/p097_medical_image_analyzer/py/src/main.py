"""Table-driven command router and stdin/stdout loop."""

import sys

from journal import JournalLog
from lexer import decode_id, decode_uint, only_keys, parse_fields, tokenize
from metrics import inspect_lines, report_lines
from ops import OperationEngine
from registry import Registry
from search import filter_studies, leaderboard

FILTER_KEYS = ("modality", "region", "status", "minScore", "maxScore")


def handle_rollback(fields, registry, journal):
    if not only_keys(fields, ("steps",), ()):
        return ["ERR SYNTAX"]
    steps = decode_uint(fields["steps"])
    if steps is None:
        return ["ERR ARG"]
    if steps < 1 or steps > 64:
        return ["ERR RANGE"]
    actual, remaining = journal.rollback(registry, steps)
    if actual is None:
        return ["ERR EMPTY"]
    return [f"OK ROLLBACK steps={actual} depth={remaining}"]


def dispatch(command, fields, registry, journal, engine):
    """Route one decoded command to a query or mutation handler."""
    if command == "REGISTER":
        return engine.register(fields)
    if command == "FIND":
        return engine.find(fields)
    if command == "ANALYZE":
        return engine.analyze(fields)
    if command == "REMOVE":
        return engine.remove(fields)
    if command == "FILTER":
        if not only_keys(fields, (), FILTER_KEYS):
            return ["ERR SYNTAX"]
        return filter_studies(registry, fields)
    if command == "LEADERBOARD":
        if not only_keys(fields, ("top",), ("modality", "region")):
            return ["ERR SYNTAX"]
        top = decode_uint(fields["top"])
        if top is None:
            return ["ERR ARG"]
        if top < 1 or top > 20:
            return ["ERR RANGE"]
        extra = {k: fields[k] for k in ("modality", "region") if k in fields}
        return leaderboard(registry, top, extra)
    if command == "ROLLBACK":
        return handle_rollback(fields, registry, journal)
    if command == "INSPECT":
        if not only_keys(fields, ("id",)):
            return ["ERR SYNTAX"]
        ident = decode_id(fields["id"])
        if ident is None:
            return ["ERR ARG"]
        study = registry.get(ident)
        if study is None:
            return ["ERR NOT_FOUND"]
        return inspect_lines(study)
    if command == "REPORT":
        if not only_keys(fields, ("id",)):
            return ["ERR SYNTAX"]
        ident = decode_id(fields["id"])
        if ident is None:
            return ["ERR ARG"]
        study = registry.get(ident)
        if study is None:
            return ["ERR NOT_FOUND"]
        if not study.analyzed:
            return ["ERR STATE"]
        return report_lines(study)
    return ["ERR SYNTAX"]


def run(stream):
    """Process lines until EXIT, QUIT, or EOF."""
    registry = Registry()
    journal = JournalLog()
    engine = OperationEngine(registry, journal)
    for line in stream:
        tokens = tokenize(line)
        if not tokens:
            continue
        command = tokens[0].upper()
        if command in ("EXIT", "QUIT"):
            if len(tokens) == 1:
                break
            print("ERR SYNTAX")
            continue
        fields, error = parse_fields(tokens[1:])
        output = ["ERR SYNTAX"] if error else dispatch(
            command, fields, registry, journal, engine
        )
        for message in output:
            print(message)


def main():
    run(sys.stdin)


if __name__ == "__main__":
    main()
