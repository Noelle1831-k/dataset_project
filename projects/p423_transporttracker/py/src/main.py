"""stdin-to-stdout command dispatcher for TransportTracker."""

import sys

from parser import tokenize
from store import Store
from history import History
from mutations import add_vehicle, update_vehicle, delete_vehicle
from ranking import rank_command, trip_command
from analytics import stats_command


def dispatch(tokens, store, history):
    command = tokens[0]
    args = tokens[1:]
    if command == "ADD":
        return add_vehicle(store, history, args)
    if command == "UPDATE":
        return update_vehicle(store, history, args)
    if command == "DEL":
        return delete_vehicle(store, history, args)
    if command == "RANK":
        return rank_command(store, args)
    if command == "TRIP":
        return trip_command(store, args)
    if command == "STATS":
        if len(args) != 0:
            return "ERR SYNTAX"
        return stats_command(store)
    if command == "UNDO":
        if len(args) != 0:
            return "ERR SYNTAX"
        return history.undo(store)
    return "ERR UNKNOWN"


def run(lines):
    store = Store()
    history = History()
    output = []
    for raw in lines:
        tokens = tokenize(raw)
        if not tokens:
            continue
        if tokens[0] == "QUIT":
            if len(tokens) == 1:
                break
            output.append("ERR SYNTAX")
            continue
        output.append(dispatch(tokens, store, history))
    return "\n".join(output)


def main():
    text = sys.stdin.read()
    result = run(text.splitlines())
    if result:
        print(result)
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
