"""stdin/stdout command loop for the data profiler."""

import sys

from parser import parse_command, split_line, parse_int, valid_field
from store import Store
from history import History, apply_undo
from mutations import create_row, update_row, delete_row
from query import run_query
from ranking import rank_rows, parse_limit
from analytics import profile_report


def print_rows(label, rows):
    print(label, len(rows))
    for row in rows:
        score = "_" if row.score < 0 else str(row.score)
        print("ROW {} {} {} {}".format(row.id, row.name, score, row.city))


def handle_query(store, args):
    field, op, target = args
    if not valid_field(field):
        return "ERR FIELD"
    if field == "score":
        if op not in ("=", "!=", "<", "<=", ">", ">="):
            return "ERR OP"
        if target != "_" and parse_int(target) is None:
            return "ERR VALUE"
    elif op not in ("=", "!=", "~"):
        return "ERR OP"
    rows = run_query(store, field, op, target)
    print_rows("MATCH", rows)
    return None


def dispatch(store, history, command, args):
    if command == "CREATE":
        print(create_row(store, history, args))
    elif command == "UPDATE":
        print(update_row(store, history, args))
    elif command == "DELETE":
        print(delete_row(store, history, args))
    elif command == "UNDO":
        print(apply_undo(store, history))
    elif command == "QUERY":
        message = handle_query(store, args)
        if message is not None:
            print(message)
    elif command == "RANK":
        limit = parse_limit(args[0])
        if limit is None:
            print("ERR K")
            return
        print_rows("RANK", rank_rows(store, limit))
    elif command == "PROFILE":
        for line in profile_report(store):
            print(line)
    else:
        print("ERR SYNTAX")


def main():
    store = Store()
    history = History()
    for raw in sys.stdin:
        tokens = split_line(raw)
        if not tokens:
            continue
        parsed = parse_command(tokens)
        if parsed is None:
            print("ERR SYNTAX")
            continue
        command, args = parsed
        if command == "QUIT":
            break
        dispatch(store, history, command, args)


if __name__ == "__main__":
    main()
