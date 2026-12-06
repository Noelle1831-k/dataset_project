"""stdin -> stdout command dispatcher for the vendor engine."""

import sys

from analytics import format_rows, report_lines
from history import History
from mutations import add_vendor, delete_vendor, review_vendor, update_vendor
from parser import (parse_add, parse_alerts, parse_id, parse_list, parse_review,
                    parse_top, parse_update, tokenize)
from query import alert_vendors, find_vendor, list_by_tier
from ranking import top_vendors
from store import Store


def handle_add(store, history, tokens):
    error, vendor = parse_add(tokens)
    if error is not None:
        return [error]
    if store.has(vendor["id"]):
        return ["ERR DUP"]
    history.record(store)
    add_vendor(store, vendor)
    return ["OK ADD %d" % vendor["id"]]


def handle_update(store, history, tokens):
    error, payload = parse_update(tokens)
    if error is not None:
        return [error]
    vid, field, value = payload
    if not store.has(vid):
        return ["ERR NOTFOUND"]
    history.record(store)
    update_vendor(store, vid, field, value)
    return ["OK UPD %d" % vid]


def handle_delete(store, history, tokens):
    if len(tokens) != 2:
        return ["ERR SYNTAX"]
    error, vid = parse_id(tokens[1])
    if error is not None:
        return [error]
    if not store.has(vid):
        return ["ERR NOTFOUND"]
    history.record(store)
    delete_vendor(store, vid)
    return ["OK DEL %d" % vid]


def handle_review(store, history, tokens):
    error, payload = parse_review(tokens)
    if error is not None:
        return [error]
    vid, delta = payload
    if find_vendor(store, vid) is None:
        return ["ERR NOTFOUND"]
    history.record(store)
    score = review_vendor(store, vid, delta)
    return ["OK REVIEW %d %d" % (vid, score)]


def handle_top(store, tokens):
    error, payload = parse_top(tokens)
    if error is not None:
        return [error]
    limit, tier = payload
    rows = top_vendors(store, limit, tier)
    lines = ["TOP %d" % len(rows)]
    lines.extend(format_rows(rows))
    return lines


def handle_list(store, tokens):
    error, tier = parse_list(tokens)
    if error is not None:
        return [error]
    rows = list_by_tier(store, tier)
    lines = ["LIST %d" % len(rows)]
    lines.extend(format_rows(rows))
    return lines


def handle_alerts(store, tokens):
    error, unused = parse_alerts(tokens)
    if error is not None:
        return [error]
    rows = alert_vendors(store)
    lines = ["ALERTS %d" % len(rows)]
    lines.extend(format_rows(rows))
    return lines


def handle_undo(store, history, tokens):
    if len(tokens) != 1:
        return ["ERR SYNTAX"]
    if history.undo(store):
        return ["OK UNDO"]
    return ["ERR EMPTY"]


def dispatch(store, history, tokens):
    command = tokens[0].upper()
    if command == "ADD":
        return handle_add(store, history, tokens)
    if command == "UPD":
        return handle_update(store, history, tokens)
    if command == "DEL":
        return handle_delete(store, history, tokens)
    if command == "REVIEW":
        return handle_review(store, history, tokens)
    if command == "TOP":
        return handle_top(store, tokens)
    if command == "LIST":
        return handle_list(store, tokens)
    if command == "ALERTS":
        return handle_alerts(store, tokens)
    if command == "UNDO":
        return handle_undo(store, history, tokens)
    if command == "REPORT":
        if len(tokens) != 1:
            return ["ERR SYNTAX"]
        return report_lines(store)
    return ["ERR SYNTAX"]


def run(stream):
    store = Store()
    history = History()
    output = []
    for raw in stream:
        tokens = tokenize(raw)
        if len(tokens) == 0:
            continue
        if tokens[0].upper() == "QUIT":
            if len(tokens) != 1:
                output.append("ERR SYNTAX")
                continue
            break
        output.extend(dispatch(store, history, tokens))
    return output


def main():
    output = run(sys.stdin)
    for line in output:
        print(line)


if __name__ == "__main__":
    main()
