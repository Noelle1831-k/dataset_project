"""stdin/stdout command router for the NoteHub notebook engine."""

import sys

from parser import split_line, command_name
from store import Store
from history import History
from mutations import add_note, update_note, delete_note, batch_update
from query import render_query
from ranking import render_top
from analytics import summarize


def execute(store, history, parts):
    command = command_name(parts)
    if command == "ADD":
        message, record = add_note(store, parts)
    elif command == "UPDATE":
        message, record = update_note(store, parts)
    elif command == "DEL":
        message, record = delete_note(store, parts)
    elif command == "BATCH":
        message, record = batch_update(store, parts)
    elif command == "UNDO":
        if len(parts) != 1:
            return "ERR ARGS"
        return history.undo(store)
    elif command == "QUERY":
        return render_query(store, parts)
    elif command == "TOP":
        return render_top(store, parts)
    elif command == "STATS":
        if len(parts) != 1:
            return "ERR ARGS"
        return summarize(store)
    else:
        return "ERR UNKNOWN"
    history.remember(record)
    return message


def main():
    store = Store()
    history = History()
    lines = sys.stdin.read().splitlines()
    for raw in lines:
        parts = split_line(raw)
        if parts is None:
            continue
        if command_name(parts) == "QUIT":
            break
        print(execute(store, history, parts))


if __name__ == "__main__":
    main()
