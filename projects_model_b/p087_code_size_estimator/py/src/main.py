"""Command router and stdin-to-stdout engine loop."""

import sys

from domain import FIELDS, LIMIT, Module, build_module, normalize_lang
from lexer import decode_bounded, decode_int, parse_pairs, split_pair, tokenize, valid_id
from metrics import format_row, report_lines
from ops import OperationEngine
from search import ORDERS, SORT_KEYS, select_modules

REGISTER_KEYS = {"id", "lang", "loc", "comments", "blanks", "deps"}
UPDATE_KEYS = {"id", "field", "value"}
FILTER_KEYS = {"lang", "min_loc", "max_loc", "sort", "order", "limit"}


def error(code):
    return f"ERR {code}"


def pairs_or_error(tokens):
    if any(split_pair(token)[0] is None for token in tokens):
        return None, "SYNTAX"
    pairs = parse_pairs(tokens)
    if pairs is None:
        return None, "ARG"
    return pairs, None


def decode_number(pairs, key, default=None):
    raw = pairs.get(key)
    if raw is None:
        return default, None
    value = decode_int(raw)
    if value is None:
        return None, "ARG"
    if value < 0 or value > LIMIT:
        return None, "RANGE"
    return value, None


def register(engine, tokens):
    pairs, code = pairs_or_error(tokens)
    if code:
        return error(code)
    if set(pairs) != REGISTER_KEYS:
        return error("ARG")
    record_id = pairs["id"]
    lang = normalize_lang(pairs["lang"])
    if not valid_id(record_id) or lang is None:
        return error("ARG")
    values = {}
    for field in FIELDS:
        value, code = decode_number(pairs, field)
        if code:
            return error(code)
        values[field] = value
    module = build_module(record_id, lang, values)
    if module is None:
        return error("ARG")
    code, line = engine.register(module)
    return error(code) if code else line


def update(engine, tokens):
    pairs, code = pairs_or_error(tokens)
    if code:
        return error(code)
    if set(pairs) != UPDATE_KEYS or pairs["field"] not in FIELDS:
        return error("ARG")
    if not valid_id(pairs["id"]):
        return error("ARG")
    value, code = decode_number(pairs, "value")
    if code:
        return error(code)
    code, line = engine.update(pairs["id"], pairs["field"], value)
    return error(code) if code else line


def remove(engine, tokens):
    pairs, code = pairs_or_error(tokens)
    if code:
        return error(code)
    if set(pairs) != {"id"} or not valid_id(pairs["id"]):
        return error("ARG")
    code, line = engine.remove(pairs["id"])
    return error(code) if code else line


def rollback(engine, tokens):
    pairs, code = pairs_or_error(tokens)
    if code:
        return error(code)
    if set(pairs) != {"steps"}:
        return error("ARG")
    value = decode_bounded(pairs["steps"], 1, 1000)
    if value is None:
        return error("ARG" if decode_int(pairs["steps"]) is None else "RANGE")
    code, line = engine.rollback(value)
    return error(code) if code else line


def filter_modules(engine, tokens):
    pairs, code = pairs_or_error(tokens)
    if code:
        return error(code)
    if not set(pairs).issubset(FILTER_KEYS):
        return error("ARG")
    lang = pairs.get("lang", "ANY").upper()
    if lang != "ANY" and normalize_lang(lang) is None:
        return error("ARG")
    minimum, code = decode_number(pairs, "min_loc", 0)
    if code:
        return error(code)
    maximum, code = decode_number(pairs, "max_loc", LIMIT)
    if code:
        return error(code)
    limit, code = decode_number(pairs, "limit", 5)
    if code:
        return error(code)
    if minimum > maximum or limit > 50:
        return error("RANGE")
    sort_key = pairs.get("sort", "loc").lower()
    order = pairs.get("order", "desc").lower()
    if sort_key not in SORT_KEYS or order not in ORDERS:
        return error("ARG")
    ordered, shown = select_modules(
        engine.registry.items(), lang, minimum, maximum, sort_key, order == "desc", limit
    )
    lines = [f"RESULT count={len(ordered)} shown={len(shown)}"]
    for module in shown:
        lines.append(format_row(module))
    return "\n".join(lines)


def report(engine, tokens):
    if tokens:
        return error("ARG")
    return "\n".join(report_lines(engine.registry.items()))


def route(engine, line):
    tokens = tokenize(line)
    if not tokens:
        return None, False
    command = tokens[0].upper()
    if command in ("EXIT", "QUIT"):
        if len(tokens) > 1:
            return error("ARG"), False
        return None, True
    if command == "REGISTER":
        return register(engine, tokens[1:]), False
    if command == "UPDATE":
        return update(engine, tokens[1:]), False
    if command == "REMOVE":
        return remove(engine, tokens[1:]), False
    if command == "ROLLBACK":
        return rollback(engine, tokens[1:]), False
    if command == "FILTER":
        return filter_modules(engine, tokens[1:]), False
    if command == "REPORT":
        return report(engine, tokens[1:]), False
    return error("COMMAND"), False


def run(stream):
    engine = OperationEngine()
    for raw in stream:
        line = raw.rstrip("\r\n")
        if not line.strip():
            continue
        output, stop = route(engine, line)
        if output is not None:
            print(output)
        if stop:
            break
    return 0


def main():
    return run(sys.stdin)


if __name__ == "__main__":
    raise SystemExit(main())
