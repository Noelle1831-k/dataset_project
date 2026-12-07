"""SecurityWatcher command dispatcher and stdin->stdout loop."""

import os
import sys

BASE = os.path.dirname(os.path.abspath(__file__))
if BASE not in sys.path:
    sys.path.insert(0, BASE)

from analytics import do_health
from history import History
from mutations import do_add, do_observe, do_purge, do_quarantine
from parser import tokenize
from query import do_list
from ranking import do_top
from store import Store


def dispatch(store, history, tokens):
    cmd, args = tokens
    if cmd == "ADD":
        return do_add(store, history, args)
    if cmd == "OBSERVE":
        return do_observe(store, history, args)
    if cmd == "QUARANTINE":
        return do_quarantine(store, history, args)
    if cmd == "PURGE":
        return do_purge(store, history, args)
    if cmd == "UNDO":
        if len(args) != 0:
            return ["ERR ARGS"]
        action = history.undo(store)
        if action is None:
            return ["ERR NOHIST"]
        return ["OK UNDO " + action]
    if cmd == "LIST":
        return do_list(store, args)
    if cmd == "TOP":
        return do_top(store, args)
    if cmd == "HEALTH":
        return do_health(store, args)
    return ["ERR UNKNOWN"]


def run(lines):
    store = Store()
    history = History()
    output = []
    for line in lines:
        tokens = tokenize(line)
        if tokens is None:
            continue
        if tokens[0] == "QUIT":
            break
        output.extend(dispatch(store, history, tokens))
    return output


def main():
    output = run(sys.stdin.read().splitlines())
    for line in output:
        print(line)
    return 0


if __name__ == "__main__":
    sys.exit(main())
