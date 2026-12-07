"""Standard-input command router for the Knowledge Source engine."""

import sys

import analytics
import mutations
import parser
import query
import ranking
from history import History
from store import Store


def dispatch(store, history, tokens):
    command = tokens[0]
    args = tokens[1:]
    if command == "ADD":
        return [mutations.add_item(store, history, args)]
    if command == "EDIT":
        return [mutations.edit_item(store, history, args)]
    if command == "DEL":
        return [mutations.delete_item(store, history, args)]
    if command == "SEARCH":
        return query.run_search(store, args)
    if command == "RANK":
        return ranking.run_rank(store, args)
    if command == "STATS":
        return analytics.run_stats(store, args)
    if command == "UNDO":
        if args:
            return ["ERR ARG"]
        action = history.undo(store)
        if action is None:
            return ["ERR UNDO"]
        return ["OK UNDO " + action]
    return ["ERR CMD"]


def run():
    store = Store()
    history = History()
    for raw in sys.stdin:
        tokens = parser.split_line(raw)
        if not tokens:
            continue
        if tokens[0] == "QUIT":
            if len(tokens) == 1:
                break
            print("ERR ARG")
            continue
        try:
            lines = dispatch(store, history, tokens)
        except Exception:
            lines = ["ERR ARG"]
        for line in lines:
            print(line)
    return 0


if __name__ == "__main__":
    raise SystemExit(run())
