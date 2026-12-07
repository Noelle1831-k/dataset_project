"""stdin/stdout command dispatcher for the duplicate finder."""

import sys

import analytics
import mutations
import query
import ranking
from history import History
from parser import parse_size, valid_kind
from store import FileStore


def handle(store, history, args):
    command = args[0]
    rest = args[1:]
    if command == "ADD":
        return [mutations.add_file(store, history, rest)]
    if command == "UPDATE":
        return [mutations.update_file(store, history, rest)]
    if command == "DELETE":
        return [mutations.delete_file(store, history, rest)]
    if command == "UNDO":
        if rest:
            return ["ERR SYNTAX"]
        action = history.undo(store)
        if action is None:
            return ["ERR EMPTY"]
        return ["OK UNDO %s %d" % action]
    if command == "LIST":
        if len(rest) != 2:
            return ["ERR SYNTAX"]
        low = parse_size(rest[0])
        high = parse_size(rest[1])
        if low is None or high is None:
            return ["ERR ARG"]
        if low > high:
            return ["ERR RANGE"]
        return query.format_list(store, low, high)
    if command == "DUPS":
        if len(rest) != 1:
            return ["ERR SYNTAX"]
        if not valid_kind(rest[0]):
            return ["ERR ARG"]
        return ranking.format_duplicates(store.all(), rest[0])
    if command == "STATS":
        if rest:
            return ["ERR SYNTAX"]
        return analytics.stats_lines(store)
    return ["ERR CMD"]


def main():
    store = FileStore()
    history = History()
    for line in sys.stdin:
        stripped = line.strip()
        if not stripped:
            continue
        args = stripped.split()
        if args[0] == "QUIT":
            if len(args) > 1:
                print("ERR SYNTAX")
                continue
            break
        for output in handle(store, history, args):
            print(output)
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
