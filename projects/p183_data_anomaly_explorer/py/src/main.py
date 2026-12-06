"""Command router and the stdin to stdout execution loop."""

import sys

from parser import (
    tokenize, parse_int, parse_bp, parse_count, valid_ident,
    valid_metric, in_value_range, MAX_ID_LEN,
)
from store import new_store
from history import new_history, undo
from mutations import apply_add, apply_upd, apply_del
from analytics import describe, format_stats
from ranking import rank_top, scan_anomalies
from query import range_scan, bounds_ok


def handle_add(store, hist, tokens):
    status, payload = apply_add(store, hist, tokens[1], tokens[2], tokens[3])
    if status == "OK":
        return "OK ADDED " + payload
    return payload


def handle_upd(store, hist, tokens):
    status, payload = apply_upd(store, hist, tokens[1], tokens[2])
    if status == "OK":
        return "OK UPDATED " + payload
    return payload


def handle_del(store, hist, tokens):
    status, payload = apply_del(store, hist, tokens[1])
    if status == "OK":
        return "OK DELETED " + payload
    return payload


def handle_undo(store, hist):
    pid = undo(store, hist)
    if pid is None:
        return "ERR UNDO"
    return "OK UNDONE " + pid


def handle_range(store, tokens):
    if not valid_metric(tokens[1]):
        return "ERR ID"
    lo = parse_int(tokens[2])
    hi = parse_int(tokens[3])
    if lo is None or hi is None:
        return "ERR ARG"
    if not in_value_range(lo) or not in_value_range(hi):
        return "ERR ARG"
    if not bounds_ok(lo, hi):
        return "ERR ARG"
    rows = range_scan(store, tokens[1], lo, hi)
    lines = ["LIST " + str(len(rows))]
    for value, pid in rows:
        lines.append("ITEM {} {}".format(pid, value))
    return "\n".join(lines)


def handle_scan(store, tokens):
    bp = parse_bp(tokens[2])
    k = parse_count(tokens[3])
    if not valid_metric(tokens[1]) or bp is None or k is None:
        return "ERR ARG"
    total, flagged = scan_anomalies(store, tokens[1], bp, k)
    lines = ["ANOM " + str(total)]
    for score, dev, pid, value in flagged:
        lines.append("ITEM {} {} {} {}".format(pid, value, dev, score))
    return "\n".join(lines)


def handle_top(store, tokens):
    k = parse_count(tokens[2])
    if not valid_metric(tokens[1]) or k is None:
        return "ERR ARG"
    rows = rank_top(store, tokens[1], k)
    lines = ["TOP " + str(len(rows))]
    position = 1
    for score, dev, pid, value in rows:
        lines.append("RANK {} {} {} {}".format(position, pid, value, score))
        position += 1
    return "\n".join(lines)


def handle_stats(store, tokens):
    if not valid_metric(tokens[1]):
        return "ERR ID"
    stats = describe(store, tokens[1])
    return format_stats(stats)


def dispatch(store, hist, tokens):
    cmd = tokens[0]
    if cmd == "ADD":
        if len(tokens) != 4:
            return "ERR SYNTAX"
        return handle_add(store, hist, tokens)
    if cmd == "UPD":
        if len(tokens) != 3:
            return "ERR SYNTAX"
        return handle_upd(store, hist, tokens)
    if cmd == "DEL":
        if len(tokens) != 2:
            return "ERR SYNTAX"
        return handle_del(store, hist, tokens)
    if cmd == "UNDO":
        if len(tokens) != 1:
            return "ERR SYNTAX"
        return handle_undo(store, hist)
    if cmd == "RANGE":
        if len(tokens) != 4:
            return "ERR SYNTAX"
        return handle_range(store, tokens)
    if cmd == "SCAN":
        if len(tokens) != 4:
            return "ERR SYNTAX"
        return handle_scan(store, tokens)
    if cmd == "TOP":
        if len(tokens) != 3:
            return "ERR SYNTAX"
        return handle_top(store, tokens)
    if cmd == "STATS":
        if len(tokens) != 2:
            return "ERR SYNTAX"
        return handle_stats(store, tokens)
    return "ERR CMD"


def run(lines):
    store = new_store()
    hist = new_history()
    for raw in lines:
        tokens = tokenize(raw)
        if not tokens:
            continue
        if tokens[0] == "QUIT":
            break
        print(dispatch(store, hist, tokens))


def main():
    text = sys.stdin.read()
    run(text.splitlines())


if __name__ == "__main__":
    main()
