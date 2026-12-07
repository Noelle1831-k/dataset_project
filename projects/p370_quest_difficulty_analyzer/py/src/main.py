"""stdin to stdout command router for the quest difficulty analyzer."""

import sys

import analytics
import history
import mutations
import parser
import query
import ranking
from store import Store


def handle(store, line):
    tokens = parser.tokenize(line)
    if not tokens:
        return True
    command = tokens[0]
    args = tokens[1:]
    if command == "QUIT":
        return False
    elif command == "INIT":
        if len(args) != 0:
            print("ERR BAD_ARGS")
        else:
            store.reset()
            history.reset()
            print("OK INIT")
    elif command == "ADD":
        mutations.cmd_add(store, args)
    elif command == "UPDATE":
        mutations.cmd_update(store, args)
    elif command == "DELETE":
        mutations.cmd_delete(store, args)
    elif command == "RATE":
        ranking.cmd_rate(store, args)
    elif command == "QUERY":
        query.cmd_query(store, args)
    elif command == "UNDO":
        history.cmd_undo(store, args)
    elif command == "STATS":
        analytics.cmd_stats(store, args)
    else:
        print("ERR UNKNOWN_CMD")
    return True


def run():
    store = Store()
    while True:
        line = sys.stdin.readline()
        if line == "":
            break
        try:
            keep_going = handle(store, line)
        except Exception:
            print("ERR INTERNAL")
            keep_going = True
        if not keep_going:
            break
    return 0


if __name__ == "__main__":
    sys.exit(run())
