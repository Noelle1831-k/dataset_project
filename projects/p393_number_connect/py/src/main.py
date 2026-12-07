import sys

import analytics
import history
import mutations
import parser
import query
import ranking
from store import Store


def print_error(code):
    print(code)


def do_init(store, hist, parts):
    args = parser.parse_init(parts)
    if args is None:
        print_error("ERR BAD_ARGS")
        return
    rows, cols, target = args
    if rows < 1 or rows > 20 or cols < 1 or cols > 20:
        print_error("ERR RANGE")
        return
    if target < 1 or target > rows * cols:
        print_error("ERR RANGE")
        return
    store.reset(rows, cols, target)
    hist.clear()
    print(f"OK INIT {rows} {cols} {target}")


def do_set(store, hist, parts):
    args = parser.parse_set(parts)
    if args is None:
        print_error("ERR BAD_ARGS")
        return
    r, c, value = args
    error = mutations.apply_set(store, hist, r, c, value)
    if error is not None:
        print_error(error)
        return
    print(f"OK SET {r} {c} {value}")


def do_step(store, hist, parts):
    args = parser.parse_step(parts)
    if args is None:
        print_error("ERR BAD_ARGS")
        return
    r, c = args
    error = mutations.apply_step(store, hist, r, c)
    if error is not None:
        print_error(error)
        return
    complete = 1 if analytics.is_complete(store) else 0
    print(f"OK STEP {len(store.path)} {analytics.path_score(store)} {complete}")


def do_undo(store, hist, parts):
    if len(parts) != 1:
        print_error("ERR BAD_ARGS")
        return
    result = history.undo_last(store, hist)
    if result.startswith("ERR"):
        print_error(result)
        return
    print(f"OK UNDO {result}")


def do_query(store, parts):
    args = parser.parse_query(parts)
    if args is None:
        print_error("ERR BAD_ARGS")
        return
    if not store.initialized:
        print_error("ERR NO_INIT")
        return
    result = query.range_stats(store, *args)
    if result is None:
        print_error("ERR RANGE")
        return
    count, total, smallest, largest = result
    print(f"QUERY {count} {total} {smallest} {largest}")


def do_top(store, parts):
    args = parser.parse_top(parts)
    if args is None:
        print_error("ERR BAD_ARGS")
        return
    if not store.initialized:
        print_error("ERR NO_INIT")
        return
    if args <= 0:
        print_error("ERR BAD_ARGS")
        return
    result = ranking.rank_candidates(store, args)
    print(f"TOP {len(result)}")
    for rank, r, c, value, mobility in result:
        print(f"CAND {rank} {r} {c} {value} {mobility}")


def do_stats(store, hist, parts):
    if len(parts) != 1:
        print_error("ERR BAD_ARGS")
        return
    if not store.initialized:
        print_error("ERR NO_INIT")
        return
    values = analytics.stats_line(store, hist)
    fields = " ".join(str(value) for value in values)
    print(f"STATS {fields}")


def main():
    store = Store()
    hist = history.History()
    for line in sys.stdin:
        parts = parser.tokenize(line)
        if len(parts) == 0:
            continue
        command = parts[0]
        if command == "QUIT":
            break
        if command == "INIT":
            do_init(store, hist, parts)
        elif command == "SET":
            do_set(store, hist, parts)
        elif command == "STEP":
            do_step(store, hist, parts)
        elif command == "UNDO":
            do_undo(store, hist, parts)
        elif command == "QUERY":
            do_query(store, parts)
        elif command == "TOP":
            do_top(store, parts)
        elif command == "STATS":
            do_stats(store, hist, parts)
        else:
            print_error("ERR UNKNOWN")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
