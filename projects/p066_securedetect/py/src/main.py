"""SecureDetect command dispatcher and stdin -> stdout execution loop."""

import sys

import analytics
import mutations
import query
import ranking
from history import History
from parser import tokenize
from store import Store


def handle(store, hist, tokens):
    cmd = tokens[0].upper()
    args = tokens[1:]
    if cmd == "ADD":
        return mutations.apply_add(store, hist, args)
    if cmd == "UPDATE":
        return mutations.apply_update(store, hist, args)
    if cmd == "MITIGATE":
        return mutations.apply_mitigate(store, hist, args)
    if cmd == "DEL":
        return mutations.apply_delete(store, hist, args)
    if cmd == "UNDO":
        if args:
            return ["ERR SYNTAX"]
        outcome = hist.undo(store)
        if outcome is None:
            return ["ERR UNDO_EMPTY"]
        return ["OK UNDO " + outcome[0] + " " + outcome[1]]
    if cmd == "SHOW":
        return query.apply_show(store, args)
    if cmd == "QUERY":
        return query.apply_query(store, args)
    if cmd == "TOP":
        return ranking.apply_top(store, args)
    if cmd == "STATS":
        if args:
            return ["ERR SYNTAX"]
        return [analytics.stats_line(store)]
    if cmd == "LOG":
        if args:
            return ["ERR SYNTAX"]
        return hist.log_lines()
    return ["ERR SYNTAX"]


def run(stream):
    store = Store()
    hist = History()
    for raw in stream:
        tokens = tokenize(raw)
        if not tokens:
            continue
        if tokens[0].startswith("#"):
            continue
        if tokens[0] == "QUIT":
            break
        for line in handle(store, hist, tokens):
            print(line)


def main():
    run(sys.stdin)
    return 0


if __name__ == "__main__":
    sys.exit(main())
