"""Command router and stdin-to-stdout execution loop."""

import sys

from parser import tokenize, parse_id, parse_value, parse_k
from store import make_store
from history import make_history
from mutations import add_record, update_record, delete_record
from query import query_range, query_reply
from ranking import prediction_reply
from analytics import stats_reply


def parse_values(tokens):
    """Parse feature and target tokens into a tuple or None."""
    x1 = parse_value(tokens[0])
    x2 = parse_value(tokens[1])
    y = parse_value(tokens[2])
    if x1 is None or x2 is None or y is None:
        return None
    return (x1, x2, y)


def handle(tokens, store, history):
    """Execute one tokenized command and return its output line."""
    command = tokens[0]
    if command == "ADD":
        if len(tokens) != 5:
            return "ERR ARGS"
        record_id = parse_id(tokens[1])
        values = parse_values(tokens[2:5])
        if record_id is None or values is None:
            return "ERR INT"
        error = add_record(store, history, record_id,
                           values[0], values[1], values[2])
        return error if error else "OK"
    if command == "UPDATE":
        if len(tokens) != 5:
            return "ERR ARGS"
        record_id = parse_id(tokens[1])
        values = parse_values(tokens[2:5])
        if record_id is None or values is None:
            return "ERR INT"
        error = update_record(store, history, record_id,
                              values[0], values[1], values[2])
        return error if error else "OK"
    if command == "DEL":
        if len(tokens) != 2:
            return "ERR ARGS"
        record_id = parse_id(tokens[1])
        if record_id is None:
            return "ERR INT"
        error = delete_record(store, history, record_id)
        return error if error else "OK"
    if command == "UNDO":
        if len(tokens) != 1:
            return "ERR ARGS"
        return history.undo(store)
    if command == "QUERY":
        if len(tokens) != 3:
            return "ERR ARGS"
        low = parse_value(tokens[1])
        high = parse_value(tokens[2])
        if low is None or high is None:
            return "ERR INT"
        if low > high:
            return "ERR RANGE"
        return query_reply(query_range(store, low, high))
    if command == "PREDICT":
        if len(tokens) != 4:
            return "ERR ARGS"
        k = parse_k(tokens[1])
        x1 = parse_value(tokens[2])
        x2 = parse_value(tokens[3])
        if k is None or x1 is None or x2 is None:
            return "ERR INT"
        return prediction_reply(store, k, x1, x2)
    if command == "STATS":
        if len(tokens) != 1:
            return "ERR ARGS"
        return stats_reply(store)
    return "ERR CMD"


def main():
    """Read commands until EOF or QUIT, always exiting successfully."""
    store = make_store()
    history = make_history()
    for raw_line in sys.stdin:
        line = raw_line.strip()
        if not line:
            continue
        tokens = tokenize(line)
        if not tokens:
            continue
        if tokens[0] == "QUIT":
            if len(tokens) == 1:
                break
            print("ERR ARGS")
            continue
        print(handle(tokens, store, history))
    return 0


if __name__ == "__main__":
    sys.exit(main())
