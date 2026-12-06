"""TimeTrack stdin-to-stdout command router."""

import sys

import analytics
from history import History, undo_last
from mutations import add_entry, delete_entry, update_entry
from parser import (
    MAX_MINUTES,
    parse_bounded,
    tokenize,
    valid_category,
    valid_id,
)
from query import list_entries, parse_filter
from ranking import select_top
from store import Store

MAX_TOP = 100
MAX_OFFSET = 1000000
MAX_LIMIT = 10000


def handle_add(store, history, tokens):
    if len(tokens) != 4:
        return ["ERR ARG"]
    if not valid_id(tokens[1]) or not valid_category(tokens[2]):
        return ["ERR ARG"]
    minutes = parse_bounded(tokens[3], 0, MAX_MINUTES)
    if minutes is None:
        return ["ERR DUR"]
    return [add_entry(store, history, tokens[1], tokens[2], minutes)]


def handle_update(store, history, tokens):
    if len(tokens) != 4:
        return ["ERR ARG"]
    if not valid_id(tokens[1]) or not valid_category(tokens[2]):
        return ["ERR ARG"]
    minutes = parse_bounded(tokens[3], 0, MAX_MINUTES)
    if minutes is None:
        return ["ERR DUR"]
    return [update_entry(store, history, tokens[1], tokens[2], minutes)]


def handle_delete(store, history, tokens):
    if len(tokens) != 2:
        return ["ERR ARG"]
    if not valid_id(tokens[1]):
        return ["ERR ARG"]
    return [delete_entry(store, history, tokens[1])]


def handle_list(store, tokens):
    if len(tokens) not in (1, 2, 4):
        return ["ERR ARG"]
    category = None
    offset = 0
    limit = MAX_LIMIT
    if len(tokens) >= 2:
        category, ok = parse_filter(tokens[1])
        if not ok:
            return ["ERR ARG"]
    if len(tokens) == 4:
        offset = parse_bounded(tokens[2], 0, MAX_OFFSET)
        limit = parse_bounded(tokens[3], 0, MAX_LIMIT)
        if offset is None or limit is None:
            return ["ERR ARG"]
    rows = list_entries(store, category, offset, limit)
    lines = []
    for entry in rows:
        lines.append("ROW {} {} {}".format(entry.entry_id, entry.category, entry.minutes))
    lines.append("END {}".format(len(rows)))
    return lines


def handle_top(store, tokens):
    if len(tokens) not in (2, 3):
        return ["ERR ARG"]
    limit = parse_bounded(tokens[1], 1, MAX_TOP)
    if limit is None:
        return ["ERR ARG"]
    category = None
    if len(tokens) == 3:
        category, ok = parse_filter(tokens[2])
        if not ok:
            return ["ERR ARG"]
    rows = select_top(store, limit, category)
    lines = []
    position = 0
    for entry in rows:
        position += 1
        lines.append(
            "TOP {} {} {} {}".format(
                position, entry.entry_id, entry.category, entry.minutes
            )
        )
    lines.append("END {}".format(len(rows)))
    return lines


def handle_category(store, tokens):
    if len(tokens) != 2:
        return ["ERR ARG"]
    if not valid_category(tokens[1]):
        return ["ERR ARG"]
    summary = analytics.category_summary(store, tokens[1])
    if summary is None:
        return ["ERR NOCAT"]
    return [analytics.format_category(summary)]


def dispatch(store, history, line):
    tokens = tokenize(line)
    if not tokens:
        return [], False
    command = tokens[0]
    if command == "ADD":
        return handle_add(store, history, tokens), False
    if command == "UPDATE":
        return handle_update(store, history, tokens), False
    if command == "DEL":
        return handle_delete(store, history, tokens), False
    if command == "UNDO":
        if len(tokens) != 1:
            return ["ERR ARG"], False
        status, entry_id = undo_last(store, history)
        if status != "OK":
            return [status], False
        return ["OK UNDO " + entry_id], False
    if command == "LIST":
        return handle_list(store, tokens), False
    if command == "TOP":
        return handle_top(store, tokens), False
    if command == "CAT":
        return handle_category(store, tokens), False
    if command == "STATS":
        if len(tokens) != 1:
            return ["ERR ARG"], False
        return [analytics.format_stats(analytics.compute_stats(store))], False
    if command == "QUIT":
        if len(tokens) != 1:
            return ["ERR ARG"], False
        return [], True
    return ["ERR CMD"], False


def main():
    store = Store()
    history = History()
    for line in sys.stdin:
        lines, stop = dispatch(store, history, line)
        for out in lines:
            print(out)
        if stop:
            break
    return 0


if __name__ == "__main__":
    sys.exit(main())
