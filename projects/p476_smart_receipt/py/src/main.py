"""Command router and stdin -> stdout execution loop."""
import sys
from store import Store
from history import History
import mutations
import query
import ranking
import analytics


def dispatch(store, history, tokens):
    command = tokens[0]
    args = tokens[1:]
    if command == "ADD":
        return [mutations.apply_add(store, history, args)]
    if command == "UPD":
        return [mutations.apply_upd(store, history, args)]
    if command == "DEL":
        return [mutations.apply_del(store, history, args)]
    if command == "GET":
        return query.handle_get(store, args)
    if command == "LIST":
        return query.handle_list(store, args)
    if command == "TOP":
        return ranking.handle_top(store, args)
    if command == "STAT":
        return analytics.handle_stat(store, args)
    if command == "UNDO":
        return [history.undo(store)]
    return ["ERR CMD"]


def run_stream(stream, out):
    store = Store()
    history = History()
    for raw in stream:
        tokens = raw.split()
        if not tokens:
            continue
        if tokens[0] == "QUIT":
            break
        for line in dispatch(store, history, tokens):
            out.write(line + "\n")
    return 0


def main():
    return run_stream(sys.stdin, sys.stdout)


if __name__ == "__main__":
    sys.exit(main())
