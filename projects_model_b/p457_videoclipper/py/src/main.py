"""Table-driven command router and stdin/stdout engine loop."""

import sys

from lexer import decode_int, decode_limit, decode_word, is_order, is_sort_key
from lexer import split_tokens
from metrics import render_filter, render_inspect, render_report
from ops import create_engine
from search import select_clips


def handle_register(engine, tokens):
    if len(tokens) != 7:
        return ["ERR SYNTAX"]
    ident, source = decode_word(tokens[1]), decode_word(tokens[2])
    values = [decode_int(token) for token in tokens[3:]]
    if ident is None or source is None or any(v is None for v in values):
        return ["ERR ARG"]
    return engine.register(ident, source, *values)


def handle_update(engine, tokens):
    if len(tokens) != 6:
        return ["ERR SYNTAX"]
    ident = decode_word(tokens[1])
    values = [decode_int(token) for token in tokens[2:]]
    if ident is None or any(v is None for v in values):
        return ["ERR ARG"]
    return engine.update(ident, *values)


def handle_filter(engine, tokens):
    if len(tokens) != 7:
        return ["ERR SYNTAX"]
    source = tokens[1]
    if source != "*" and decode_word(source) is None:
        return ["ERR ARG"]
    bounds = [decode_int(tokens[2]), decode_int(tokens[3])]
    limit = decode_limit(tokens[6])
    if any(v is None for v in bounds) or limit is None:
        return ["ERR ARG"]
    if bounds[0] < 0 or bounds[1] < 0:
        return ["ERR ARG"]
    if not is_sort_key(tokens[4]) or not is_order(tokens[5]):
        return ["ERR ARG"]
    if bounds[0] > bounds[1]:
        return ["ERR RANGE"]
    total, rows = select_clips(
        engine.registry, source, bounds[0], bounds[1], tokens[4], tokens[5],
        limit
    )
    return render_filter(total, rows)


def route(engine, tokens):
    command = tokens[0]
    if command in ("EXIT", "QUIT"):
        return [], True
    if command == "REGISTER":
        return handle_register(engine, tokens), False
    if command == "UPDATE":
        return handle_update(engine, tokens), False
    if command == "REMOVE":
        if len(tokens) != 2:
            return ["ERR SYNTAX"], False
        ident = decode_word(tokens[1])
        return (["ERR ARG"] if ident is None else engine.remove(ident)), False
    if command == "ROLLBACK":
        if len(tokens) != 2:
            return ["ERR SYNTAX"], False
        revision = decode_int(tokens[1])
        if revision is None:
            return ["ERR ARG"], False
        return engine.rollback(revision), False
    if command == "FILTER":
        return handle_filter(engine, tokens), False
    if command == "REPORT":
        if len(tokens) != 1:
            return ["ERR SYNTAX"], False
        return render_report(engine.registry.all_clips()), False
    if command == "INSPECT":
        if len(tokens) != 2:
            return ["ERR SYNTAX"], False
        ident = decode_word(tokens[1])
        if ident is None:
            return ["ERR ARG"], False
        clip = engine.registry.get(ident)
        if clip is None:
            return ["ERR NOT_FOUND"], False
        return render_inspect(clip, engine.revision), False
    return ["ERR UNKNOWN"], False


def run(stream):
    engine = create_engine()
    for line in stream:
        tokens = split_tokens(line)
        if not tokens:
            continue
        lines, stop = route(engine, tokens)
        for result_line in lines:
            print(result_line)
        if stop:
            break
    return 0


if __name__ == "__main__":
    sys.exit(run(sys.stdin))
