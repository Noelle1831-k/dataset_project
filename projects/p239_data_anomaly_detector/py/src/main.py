"""Command router and stdin -> stdout execution loop."""

import sys

from analytics import compute_stats, detect, format_anomaly, format_stats
from history import History
from mutations import add_record, batch_apply, batch_limit_ok, del_record, set_record
from parser import parse_bounded, parse_id, parse_int, parse_value, tokenize
from query import bounds_valid, format_listing, scan
from store import Dataset


def handle_add(dataset, history, tokens):
    if len(tokens) != 3:
        return ["ERR SYNTAX"]
    ident = parse_id(tokens[1])
    if ident is None:
        return ["ERR SYNTAX"]
    value = parse_value(tokens[2])
    if value is None:
        if parse_int(tokens[2]) is None:
            return ["ERR TYPE"]
        return ["ERR RANGE"]
    code = add_record(dataset, history, ident, value)
    return ["ERR " + code] if code else ["OK " + str(dataset.count())]


def handle_set(dataset, history, tokens):
    if len(tokens) != 3:
        return ["ERR SYNTAX"]
    ident = parse_id(tokens[1])
    if ident is None:
        return ["ERR SYNTAX"]
    value = parse_value(tokens[2])
    if value is None:
        if parse_int(tokens[2]) is None:
            return ["ERR TYPE"]
        return ["ERR RANGE"]
    code = set_record(dataset, history, ident, value)
    return ["ERR " + code] if code else ["OK " + str(dataset.count())]


def handle_del(dataset, history, tokens):
    if len(tokens) != 2:
        return ["ERR SYNTAX"]
    ident = parse_id(tokens[1])
    if ident is None:
        return ["ERR SYNTAX"]
    code = del_record(dataset, history, ident)
    return ["ERR " + code] if code else ["OK " + str(dataset.count())]


def handle_batch(dataset, history, tokens):
    size = parse_int(tokens[1]) if len(tokens) >= 2 else None
    if size is None:
        return ["ERR TYPE"]
    if not batch_limit_ok(size):
        return ["ERR RANGE"]
    if len(tokens) != 2 + size * 2:
        return ["ERR SYNTAX"]
    entries = []
    index = 0
    while index < size:
        ident = parse_id(tokens[2 + index * 2])
        if ident is None:
            return ["ERR SYNTAX"]
        raw = tokens[3 + index * 2]
        value = parse_value(raw)
        if value is None:
            if parse_int(raw) is None:
                return ["ERR TYPE"]
            return ["ERR RANGE"]
        entries.append((ident, value))
        index += 1
    code = batch_apply(dataset, history, entries)
    return ["ERR " + code] if code else ["OK " + str(dataset.count())]


def handle_undo(dataset, history, tokens):
    if len(tokens) != 1:
        return ["ERR SYNTAX"]
    restored = history.undo(dataset)
    if restored is None:
        return ["ERR EMPTY"]
    return ["OK " + str(dataset.count())]


def handle_list(dataset, history, tokens):
    if len(tokens) != 1 and len(tokens) != 3:
        return ["ERR SYNTAX"]
    low = parse_value("-100000")
    high = parse_value("100000")
    if len(tokens) == 3:
        low_token = parse_int(tokens[1])
        high_token = parse_int(tokens[2])
        if low_token is None or high_token is None:
            return ["ERR TYPE"]
        low = low_token
        high = high_token
        if not bounds_valid(low, high):
            return ["ERR RANGE"]
    pairs = scan(dataset, low, high)
    return format_listing(pairs)


def handle_stats(dataset, history, tokens):
    if len(tokens) != 1:
        return ["ERR SYNTAX"]
    return [format_stats(compute_stats(dataset))]


def handle_anom(dataset, history, tokens):
    if len(tokens) != 3:
        return ["ERR SYNTAX"]
    alpha = parse_bounded(tokens[1], 1, 10000)
    if alpha is None:
        return ["ERR TYPE"] if parse_int(tokens[1]) is None else ["ERR RANGE"]
    limit = parse_bounded(tokens[2], 1, 100)
    if limit is None:
        return ["ERR TYPE"] if parse_int(tokens[2]) is None else ["ERR RANGE"]
    found, shown = detect(dataset, alpha, limit)
    return format_anomaly(found, shown)


HANDLERS = {
    "ADD": handle_add,
    "SET": handle_set,
    "DEL": handle_del,
    "BATCH": handle_batch,
    "UNDO": handle_undo,
    "LIST": handle_list,
    "STATS": handle_stats,
    "ANOM": handle_anom,
}


def dispatch(dataset, history, line):
    tokens = tokenize(line)
    if not tokens:
        return []
    command = tokens[0].upper()
    handler = HANDLERS.get(command)
    if handler is None:
        return ["ERR CMD"]
    return handler(dataset, history, tokens)


def run(lines):
    dataset = Dataset()
    history = History()
    output = []
    for raw in lines:
        tokens = tokenize(raw)
        if not tokens:
            continue
        if tokens[0].upper() in ("QUIT", "EOF"):
            break
        output.extend(dispatch(dataset, history, raw))
    return output


def main():
    lines = list(sys.stdin)
    for text in run(lines):
        print(text)
    return 0


if __name__ == "__main__":
    sys.exit(main())
