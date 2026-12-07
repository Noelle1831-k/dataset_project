"""stdin -> stdout command loop and dispatcher."""

import sys

import analytics
import mutations
import query
import ranking
from history import History
from parser import Err, tokenize
from store import Store

MUTATING = ("DEF", "BG", "SELECT", "REPLACE", "CROP")


def dispatch(store, history, tokens):
    """Route one tokenized command to its handler and return output lines."""
    command = tokens[0].upper()
    args = tokens[1:]
    if command == "DEF":
        return mutations.cmd_def(store, history, args)
    if command == "BG":
        return mutations.cmd_bg(store, history, args)
    if command == "SELECT":
        return mutations.cmd_select(store, history, args)
    if command == "REPLACE":
        return mutations.cmd_replace(store, history, args)
    if command == "CROP":
        return mutations.cmd_crop(store, history, args)
    if command == "QUERY":
        return query.cmd_query(store, history, args)
    if command == "TOP":
        return ranking.cmd_top(store, history, args)
    if command == "STATS":
        return analytics.cmd_stats(store, history, args)
    if command == "UNDO":
        if args:
            raise Err("ARGS")
        op = history.undo(store)
        return ["OK UNDO " + op]
    raise Err("UNKNOWN")


def run(lines):
    """Execute a stream of raw command lines, tolerating malformed records."""
    store = Store()
    history = History()
    for line in lines:
        tokens = tokenize(line)
        if not tokens:
            continue
        if tokens[0].upper() == "QUIT":
            break
        try:
            for out in dispatch(store, history, tokens):
                print(out)
        except Err as err:
            print(err.render())
    return 0


def main():
    """Read all stdin lines and run the engine."""
    data = sys.stdin.read()
    return run(data.splitlines())


if __name__ == "__main__":
    sys.exit(main())
