"""Line-oriented stdin/stdout dispatcher for the party balancer."""

import sys

from analytics import stats_line
from history import History
from mutations import mutate
from query import list_records
from ranking import best_party, top_records
from store import Store


def dispatch(tokens, store, history):
    command = tokens[0]
    if command in ("CLASS", "REMOVE", "UNDO"):
        return mutate(store, history, tokens)
    if command == "LIST":
        return list_records(store, tokens)
    if command == "TOP":
        return top_records(store, tokens)
    if command == "PARTY":
        return best_party(store, tokens)
    if command == "STATS":
        if len(tokens) != 1:
            return "ERR SYNTAX"
        return stats_line(store)
    return "ERR CMD"


def run(text):
    store = Store()
    history = History()
    for raw in text.splitlines():
        tokens = raw.split()
        if not tokens:
            continue
        if tokens[0] == "QUIT":
            break
        print(dispatch(tokens, store, history))


def main():
    run(sys.stdin.read())


if __name__ == "__main__":
    main()
