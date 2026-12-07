"""Command dispatcher and stdin-to-stdout execution loop."""

import sys

from parser import parse_int, tokenize, valid_tag, valid_token, within_range, MAX_TOKENS
from store import new_store, find_filter
from history import new_history, history_count, history_undo
from mutations import add_command, update_command, delete_command, batch_command
from query import list_filters, get_filter
from ranking import rank_filters
from analytics import build_stats


def handle(tokens, store, history):
    """Execute one command and return output lines (None means quit)."""
    command = tokens[0]
    args = tokens[1:]
    if command in ("QUIT", "EXIT"):
        return None
    if command == "ADD":
        return [add_command(store, history, args)]
    if command == "UPDATE":
        return [update_command(store, history, args)]
    if command == "DELETE":
        return [delete_command(store, history, args)]
    if command == "GET":
        if len(args) != 1:
            return ["ERR ARGS"]
        fid = parse_int(args[0])
        if fid is None:
            return ["ERR NUM"]
        if not within_range(fid, 1, 1000000000):
            return ["ERR RANGE"]
        row = get_filter(store, fid)
        return [row if row is not None else "ERR NOT_FOUND"]
    if command == "LIST":
        if len(args) != 4:
            return ["ERR ARGS"]
        category, tag = args[0], args[1]
        if category != "*" and not valid_token(category, 24):
            return ["ERR TOKEN"]
        if tag != "*" and not valid_tag(tag):
            return ["ERR TOKEN"]
        low, high = parse_int(args[2]), parse_int(args[3])
        if low is None or high is None:
            return ["ERR NUM"]
        if not within_range(low, 0, 100) or not within_range(high, 0, 100) or low > high:
            return ["ERR RANGE"]
        return list_filters(store, category, tag, low, high)
    if command == "RANK":
        if len(args) != 2:
            return ["ERR ARGS"]
        limit = parse_int(args[0])
        if limit is None:
            return ["ERR NUM"]
        if not within_range(limit, 1, 1000000):
            return ["ERR RANGE"]
        category = args[1]
        if category != "*" and not valid_token(category, 24):
            return ["ERR TOKEN"]
        return rank_filters(store, limit, category)
    if command == "STATS":
        category = "*"
        if len(args) > 1:
            return ["ERR ARGS"]
        if len(args) == 1:
            category = args[0]
            if category != "*" and not valid_token(category, 24):
                return ["ERR TOKEN"]
        return build_stats(store, category)
    if command == "BATCH":
        return [batch_command(store, history, args)]
    if command == "HISTORY":
        if args:
            return ["ERR ARGS"]
        return ["HISTORY %d" % history_count(history)]
    if command == "UNDO":
        if args:
            return ["ERR ARGS"]
        remaining = history_undo(history, store)
        if remaining is None:
            return ["ERR NO_UNDO"]
        return ["OK UNDO %d" % remaining]
    return ["ERR CMD"]


def main():
    store = new_store()
    history = new_history()
    for raw in sys.stdin:
        tokens = tokenize(raw)
        if not tokens:
            continue
        if len(tokens) > MAX_TOKENS:
            print("ERR ARGS")
            continue
        result = handle(tokens, store, history)
        if result is None:
            break
        for line in result:
            print(line)
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
