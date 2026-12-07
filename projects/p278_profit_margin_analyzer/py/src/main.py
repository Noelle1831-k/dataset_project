"""Line-protocol dispatcher for the profit margin analyzer."""

import sys

import analytics
import history
import mutations
import parser
import query
import ranking
from store import Store


def handle_line(store, undo_stack, line):
    parsed = parser.parse_command(line)
    if parsed is None:
        return []
    command, args = parsed
    if command == "ADD":
        return [mutations.add_product(store, undo_stack, args)]
    if command == "UPDATE":
        return [mutations.update_product(store, undo_stack, args)]
    if command == "DELETE":
        return [mutations.delete_product(store, undo_stack, args)]
    if command == "UNDO":
        if args:
            return ["ERR ARGS"]
        return [history.perform_undo(store, undo_stack)]
    if command == "LIST":
        if len(args) > 1:
            return ["ERR ARGS"]
        category = args[0] if args else None
        if category is not None and not parser.valid_category(category):
            return ["ERR ARGS"]
        return query.list_products(store, category)
    if command == "RANK":
        if len(args) not in (1, 2):
            return ["ERR ARGS"]
        limit = parser.parse_positive_int(args[0])
        if limit is None:
            return ["ERR ARGS"]
        category = args[1] if len(args) == 2 else None
        if category is not None and not parser.valid_category(category):
            return ["ERR ARGS"]
        return ranking.rank_lines(store, category, limit)
    if command == "REPORT":
        if len(args) > 1:
            return ["ERR ARGS"]
        category = args[0] if args else None
        if category is not None and not parser.valid_category(category):
            return ["ERR ARGS"]
        return analytics.report_lines(store, category)
    return ["ERR CMD"]


def emit(lines):
    for line in lines:
        print(line)


def main():
    store = Store()
    undo_stack = history.History()
    for raw_line in sys.stdin:
        parsed = parser.parse_command(raw_line)
        if parsed is None:
            continue
        if parsed[0] == "QUIT":
            if parsed[1]:
                print("ERR ARGS")
                continue
            break
        emit(handle_line(store, undo_stack, raw_line))


if __name__ == "__main__":
    main()
