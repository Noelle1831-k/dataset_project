"""Protocol router and stdin-to-stdout session loop."""

import sys

from journal import JournalLog
from lexer import (command_of, decode_amount, decode_day, decode_limit,
                   decode_security, decode_topk, tokenize, valid_category, valid_id)
from metrics import format_document, format_report, format_row
from ops import OperationEngine
from registry import Registry
from search import SORT_KEYS, filter_records


def handle_filter(registry, args):
    if len(args) != 6:
        return ["ERR SYNTAX"]
    category, minimum_token, maximum_token = args[0], args[1], args[2]
    security = decode_security(args[3])
    limit = decode_limit(args[5])
    if category != "*" and not valid_category(category):
        return ["ERR ARG"]
    if args[4] not in SORT_KEYS:
        return ["ERR ARG"]
    minimum = decode_amount(minimum_token)
    maximum = decode_amount(maximum_token)
    if minimum is None or maximum is None or security is None or limit is None:
        return ["ERR RANGE"]
    if minimum > maximum:
        return ["ERR RANGE"]
    rows = filter_records(registry.records(), category, minimum, maximum, security, args[4], limit)
    lines = [f"FILTER count={len(rows)}"]
    lines.extend(format_row(doc) for doc in rows)
    return lines


def handle_inspect(registry, args):
    if len(args) != 1:
        return ["ERR SYNTAX"]
    if not valid_id(args[0]):
        return ["ERR ARG"]
    doc = registry.get(args[0])
    if doc is None:
        return ["ERR NOT_FOUND"]
    return [format_document(doc)]


def handle_report(registry, args):
    if len(args) != 2:
        return ["ERR SYNTAX"]
    day = decode_day(args[0])
    top_k = decode_topk(args[1])
    if day is None or top_k is None:
        return ["ERR RANGE"]
    return format_report(day, registry.records(), top_k)


def dispatch(engine, registry, tokens):
    """Route one tokenized command and report whether the loop stops."""
    command = command_of(tokens)
    args = tokens[1:]
    if command == "REGISTER":
        return engine.register(args), False
    if command == "UPDATE":
        return engine.update(args), False
    if command == "REMOVE":
        return engine.remove(args), False
    if command == "ROLLBACK":
        return engine.rollback(args), False
    if command == "INSPECT":
        return handle_inspect(registry, args), False
    if command == "FILTER":
        return handle_filter(registry, args), False
    if command == "REPORT":
        return handle_report(registry, args), False
    return ["ERR SYNTAX"], False


def run():
    registry = Registry()
    journal = JournalLog()
    engine = OperationEngine(registry, journal)
    for raw in sys.stdin:
        tokens = tokenize(raw)
        if not tokens:
            continue
        if tokens[0] in ("EXIT", "QUIT"):
            break
        lines, stop = dispatch(engine, registry, tokens)
        for line in lines:
            print(line)
        if stop:
            break
    return 0


if __name__ == "__main__":
    raise SystemExit(run())
