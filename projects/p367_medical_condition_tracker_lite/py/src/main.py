"""stdin -> stdout command router for the condition tracker."""

import os
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))

from parser import tokenize
from store import Store
from history import History
from mutations import add_condition, log_entry, update_condition, resolve_condition, delete_condition
from query import list_conditions, trend
from ranking import rank_conditions
from analytics import stats


def dispatch(store, history, tokens):
    """Route one token list to a command handler."""
    cmd = tokens[0].upper()
    if cmd == "ADD":
        return add_condition(store, history, tokens)
    if cmd == "LOG":
        return log_entry(store, history, tokens)
    if cmd == "UPDATE":
        return update_condition(store, history, tokens)
    if cmd == "RESOLVE":
        return resolve_condition(store, history, tokens)
    if cmd == "DEL":
        return delete_condition(store, history, tokens)
    if cmd == "LIST":
        return list_conditions(store, history, tokens)
    if cmd == "RANK":
        return rank_conditions(store, history, tokens)
    if cmd == "STATS":
        return stats(store, history, tokens)
    if cmd == "TREND":
        return trend(store, history, tokens)
    if cmd == "UNDO":
        return history.undo(store, tokens)
    if cmd == "QUIT":
        return ("QUIT", [])
    return ("ERR", ["ERR CMD"])


def run(text):
    """Execute a whole stdin payload and return the output lines."""
    store = Store()
    history = History()
    out = []
    for raw in text.splitlines():
        line = raw.strip()
        if line == "":
            continue
        tokens = tokenize(line)
        if not tokens:
            continue
        kind, lines = dispatch(store, history, tokens)
        if kind == "QUIT":
            break
        for item in lines:
            out.append(item)
    return out


def main():
    data = sys.stdin.read()
    out = run(data)
    if out:
        sys.stdout.write("\n".join(out) + "\n")
    return 0


if __name__ == "__main__":
    sys.exit(main())
