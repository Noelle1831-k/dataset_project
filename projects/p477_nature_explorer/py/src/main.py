"""Line-protocol entry point and command dispatcher."""

import sys

from analytics import cmd_stats
from history import History
from mutations import cmd_add, cmd_delete, cmd_update
from parser import tokenize
from query import cmd_list
from ranking import cmd_rank
from store import Store


def execute_line(store, history, line):
    tokens = tokenize(line)
    if not tokens:
        return False
    command = tokens[0]
    args = tokens[1:]
    if command == "QUIT":
        if len(args) == 0:
            return True
        print("ERR ARG")
    elif command == "ADD":
        cmd_add(store, history, args)
    elif command == "UPDATE":
        cmd_update(store, history, args)
    elif command == "DEL":
        cmd_delete(store, history, args)
    elif command == "LIST":
        cmd_list(store, args)
    elif command == "RANK":
        cmd_rank(store, args)
    elif command == "STATS":
        cmd_stats(store, args)
    elif command == "UNDO":
        if len(args) != 0:
            print("ERR ARG")
        else:
            undone = history.undo(store)
            if undone is None:
                print("ERR EMPTY")
            else:
                print("OK UNDO " + undone)
    else:
        print("ERR CMD")
    return False


def main():
    store = Store()
    history = History()
    for line in sys.stdin:
        if execute_line(store, history, line):
            return 0
    return 0


if __name__ == "__main__":
    sys.exit(main())
