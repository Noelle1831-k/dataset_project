"""Line-protocol dispatcher for the Culture Expressions catalogue."""

import sys

from analytics import stats_line
from history import History
from mutations import add_record, remove_record, update_record
from parser import tokenize
from query import list_records, parse_filters
from ranking import format_rank, parse_rank, rank_records
from store import Store


def dispatch(tokens, store, history):
    command = tokens[0]
    args = tokens[1:]
    if command == "ADD":
        error = add_record(store, history, args)
        if error:
            return ["ERR " + error]
        return ["OK ADD " + args[0]]
    if command == "UPDATE":
        error, normalized = update_record(store, history, args)
        if error:
            return ["ERR " + error]
        return ["OK UPDATE " + args[0] + " " + args[1] + " " + normalized]
    if command == "REMOVE":
        error = remove_record(store, history, args)
        if error:
            return ["ERR " + error]
        return ["OK REMOVE " + args[0]]
    if command == "LIST":
        filters, error = parse_filters(args)
        if error:
            return ["ERR " + error]
        records = list_records(store, filters)
        lines = ["COUNT " + str(len(records))]
        for record in records:
            lines.append(
                f"REC {record.id} {record.culture} {record.form} "
                f"{record.title} {record.duration} {record.rating}"
            )
        return lines
    if command == "RANK":
        form, count, error = parse_rank(args)
        if error:
            return ["ERR " + error]
        records = rank_records(store, form, count)
        return format_rank(records)
    if command == "STATS":
        if args:
            return ["ERR SYNTAX"]
        return [stats_line(store)]
    if command == "UNDO":
        if args:
            return ["ERR SYNTAX"]
        result = history.undo(store)
        if result is None:
            return ["ERR NO_HISTORY"]
        op, ident = result
        return [f"OK UNDO {op} {ident}"]
    return ["ERR CMD"]


def main():
    store = Store()
    history = History()
    for raw in sys.stdin:
        tokens = tokenize(raw)
        if not tokens:
            continue
        if tokens[0] == "QUIT":
            if len(tokens) == 1:
                break
            print("ERR SYNTAX")
            continue
        for line in dispatch(tokens, store, history):
            print(line)
    return 0


if __name__ == "__main__":
    sys.exit(main())
