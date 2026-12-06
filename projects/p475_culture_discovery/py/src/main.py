"""Command-line entry point and protocol dispatcher."""

import sys

from parser import (
    FIELDS, is_kind, parse_count, parse_filter_region,
    parse_kind_filter, parse_quality, parse_visits, tokenize, valid_id,
    valid_region, valid_title,
)
from store import new_store
from history import new_history
from mutations import add_entry, delete_entry, undo_entry, update_entry
from query import listing_row, select_entries
from ranking import ordered_rank
from analytics import compute_stats, stats_line


def emit_error(code):
    print("ERR " + code)


def handle_add(store, history, parts):
    if len(parts) != 8:
        emit_error("ARGS")
        return
    item_id, title, region, kind = parts[1], parts[2], parts[3], parts[4]
    if not valid_id(item_id):
        emit_error("BAD_ID")
        return
    if not valid_title(title):
        emit_error("BAD_TITLE")
        return
    if not valid_region(region):
        emit_error("BAD_REGION")
        return
    if not is_kind(kind):
        emit_error("BAD_KIND")
        return
    status, quality = parse_quality(parts[5])
    if status == "ERR":
        emit_error(quality)
        return
    status, popularity = parse_quality(parts[6])
    if status == "ERR":
        emit_error(popularity)
        return
    status, visits = parse_visits(parts[7])
    if status == "ERR":
        emit_error(visits)
        return
    result = add_entry(store, history, item_id, title, region, kind,
                       quality, popularity, visits)
    if result is not None:
        emit_error(result)
        return
    print("OK ADD " + item_id)


def handle_update(store, history, parts):
    if len(parts) != 4:
        emit_error("ARGS")
        return
    item_id, field, value = parts[1], parts[2], parts[3]
    if not valid_id(item_id):
        emit_error("BAD_ID")
        return
    if field not in FIELDS:
        emit_error("BAD_FIELD")
        return
    result = update_entry(store, history, item_id, field, value)
    if result is not None:
        emit_error(result)
        return
    print("OK UPDATE " + item_id)


def handle_delete(store, history, parts):
    if len(parts) != 2:
        emit_error("ARGS")
        return
    item_id = parts[1]
    if not valid_id(item_id):
        emit_error("BAD_ID")
        return
    result = delete_entry(store, history, item_id)
    if result is not None:
        emit_error(result)
        return
    print("OK DELETE " + item_id)


def handle_undo(store, history, parts):
    if len(parts) != 1:
        emit_error("ARGS")
        return
    result = undo_entry(store, history)
    if result is None:
        emit_error("EMPTY_HISTORY")
        return
    print("OK UNDO {} {}".format(result[0], result[1]))


def handle_list(store, parts):
    if len(parts) != 5:
        emit_error("ARGS")
        return
    status, region = parse_filter_region(parts[1])
    if status == "ERR":
        emit_error(region)
        return
    status, kind = parse_kind_filter(parts[2])
    if status == "ERR":
        emit_error(kind)
        return
    status, minimum = parse_quality(parts[3])
    if status == "ERR":
        emit_error(minimum)
        return
    status, limit = parse_count(parts[4], 1000)
    if status == "ERR":
        emit_error(limit)
        return
    selected = select_entries(store, region, kind, minimum, limit)
    print("LIST {}".format(len(selected)))
    for entry in selected:
        print(listing_row(entry))


def handle_rank(store, parts):
    if len(parts) != 4:
        emit_error("ARGS")
        return
    status, limit = parse_count(parts[1], 1000)
    if status == "ERR":
        emit_error(limit)
        return
    status, region = parse_filter_region(parts[2])
    if status == "ERR":
        emit_error(region)
        return
    status, kind = parse_kind_filter(parts[3])
    if status == "ERR":
        emit_error(kind)
        return
    rows = ordered_rank(store, limit, region, kind)
    print("RANK {}".format(len(rows)))
    for row in rows:
        print(row)


def handle_stats(store, parts):
    if len(parts) != 3:
        emit_error("ARGS")
        return
    status, region = parse_filter_region(parts[1])
    if status == "ERR":
        emit_error(region)
        return
    status, kind = parse_kind_filter(parts[2])
    if status == "ERR":
        emit_error(kind)
        return
    print(stats_line(compute_stats(store, region, kind)))


def dispatch(store, history, line):
    parts = tokenize(line)
    if not parts:
        return True
    command = parts[0].upper()
    if command == "QUIT":
        if len(parts) != 1:
            emit_error("ARGS")
            return True
        return False
    if command == "ADD":
        handle_add(store, history, parts)
    elif command == "UPDATE":
        handle_update(store, history, parts)
    elif command == "DELETE":
        handle_delete(store, history, parts)
    elif command == "UNDO":
        handle_undo(store, history, parts)
    elif command == "LIST":
        handle_list(store, parts)
    elif command == "RANK":
        handle_rank(store, parts)
    elif command == "STATS":
        handle_stats(store, parts)
    else:
        emit_error("UNKNOWN_COMMAND")
    return True


def main():
    store = new_store()
    history = new_history()
    for line in sys.stdin:
        running = dispatch(store, history, line)
        if not running:
            break
    return 0


if __name__ == "__main__":
    sys.exit(main())
