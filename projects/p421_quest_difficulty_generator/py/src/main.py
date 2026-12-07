import sys

from analytics import stats_report
from history import History
from mutations import add_quest, update_quest, delete_quest
from parser import tokenize, parse_command, parse_range, valid_id
from query import query_one, list_quests
from ranking import rank_lines
from store import Store


def undo_last(store, history):
    action, qid, error = history.undo(store)
    if error is not None:
        return "ERR " + error, False
    return "OK UNDO %s %s" % (action, qid), False


def execute(store, history, line):
    tokens = tokenize(line)
    if not tokens:
        return "", False
    command, error = parse_command(tokens)
    if error is not None:
        return "ERR " + error, False
    args = tokens[1:]
    if command == "INIT":
        capacity = 100
        if args:
            capacity, error = parse_range(args[0], 1, 200)
            if error is not None:
                return "ERR " + error, False
        store.reset(capacity)
        history.clear()
        return "OK INIT %d" % capacity, False
    if command == "ADD":
        message, error = add_quest(store, history, args)
    elif command == "UPDATE":
        message, error = update_quest(store, history, args)
    elif command == "DELETE":
        message, error = delete_quest(store, history, args)
    elif command == "UNDO":
        return undo_last(store, history)
    elif command == "QUERY":
        message, error = query_one(store, args)
    elif command == "LIST":
        message, error = list_quests(store, args)
    elif command == "TOP":
        limit, error = parse_range(args[0], 1, 200)
        message = rank_lines(store.values(), limit) if error is None else None
    elif command == "STATS":
        message, error = stats_report(store), None
    else:
        return "OK BYE", True
    if error is not None:
        return "ERR " + error, False
    return message, False


def run():
    store = Store()
    history = History()
    for raw_line in sys.stdin:
        output, should_stop = execute(store, history, raw_line)
        if output:
            print(output)
        if should_stop:
            break
    return 0


if __name__ == "__main__":
    raise SystemExit(run())
