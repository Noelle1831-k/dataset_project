"""ScheduleSync stdin/stdout dispatcher."""

from parser import (parse_add, parse_update, parse_window, parse_nonneg,
                    parse_positive, parse_priority, tokenize)
from store import Store
from history import History
from mutations import add_task, update_task, delete_task, rollback
from query import query
from ranking import ranking
from analytics import report


def emit(line):
    print(line)


def run_task_command(tokens, store, history):
    if len(tokens) < 2:
        emit("ERR SYNTAX")
        return
    action = tokens[1]
    if action == "ADD":
        values = parse_add(tokens[1:])
        if values is None:
            emit("ERR ARG")
            return
        result = add_task(store, history, values)
    elif action == "UPDATE":
        values = parse_update(tokens[1:])
        if values is None:
            emit("ERR ARG")
            return
        result = update_task(store, history, values)
    elif action == "DEL":
        if len(tokens) != 3:
            emit("ERR SYNTAX")
            return
        ident = parse_positive(tokens[2])
        if ident is None:
            emit("ERR ARG")
            return
        result = delete_task(store, history, ident)
    else:
        emit("ERR SYNTAX")
        return
    if result[0] == "ERR":
        emit("ERR " + result[1])
    else:
        emit("OK %s %d" % (result[1], result[2]))


def dispatch(tokens, store, history):
    command = tokens[0]
    if command == "TASK":
        run_task_command(tokens, store, history)
    elif command == "UNDO":
        if len(tokens) != 1:
            emit("ERR SYNTAX")
            return
        result = rollback(store, history)
        if result[0] == "ERR":
            emit("ERR " + result[1])
        else:
            emit("OK UNDO %s %d" % (result[2], result[3]))
    elif command == "QUERY":
        if len(tokens) not in (3, 4):
            emit("ERR SYNTAX")
            return
        window = parse_window(tokens[:3], 3)
        minimum = None
        if len(tokens) == 4:
            minimum = parse_priority(tokens[3])
        if window is None or (len(tokens) == 4 and minimum is None):
            emit("ERR ARG")
            return
        for line in query(store, window[0], window[1], minimum):
            emit(line)
    elif command == "RANK":
        if len(tokens) != 2:
            emit("ERR SYNTAX")
            return
        limit = parse_nonneg(tokens[1])
        if limit is None:
            emit("ERR ARG")
            return
        for line in ranking(store, limit):
            emit(line)
    elif command == "REPORT":
        if len(tokens) != 3:
            emit("ERR SYNTAX")
            return
        window = parse_window(tokens, 3)
        if window is None:
            emit("ERR ARG")
            return
        emit(report(store, window[0], window[1]))
    else:
        emit("ERR SYNTAX")


def run():
    store = Store()
    history = History()
    while True:
        try:
            line = input()
        except EOFError:
            break
        tokens = tokenize(line)
        if tokens is None:
            continue
        if tokens[0] == "QUIT":
            if len(tokens) == 1:
                break
            emit("ERR SYNTAX")
            continue
        dispatch(tokens, store, history)


if __name__ == "__main__":
    run()
