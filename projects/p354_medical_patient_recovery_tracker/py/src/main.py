"""stdin -> stdout command router for the recovery tracker."""

import sys

from parser import tokenize
from store import Store
from history import History
import mutations
import query
import ranking
import analytics


def dispatch(store, history, tokens):
    """Execute one tokenized line, returning the text to print."""
    verb = tokens[0]
    args = tokens[1:]
    if verb == "ADD":
        status, entry = mutations.cmd_add(store, args)
        if status != "OK":
            return status
        history.push(entry)
        return "OK"
    if verb == "MILESTONE":
        status, entry = mutations.cmd_milestone(store, args)
        if status != "OK":
            return status
        history.push(entry)
        return "OK"
    if verb == "UPDATE":
        status, entry = mutations.cmd_update(store, args)
        if status != "OK":
            return status
        history.push(entry)
        return "OK"
    if verb == "DEL":
        status, entry = mutations.cmd_delete(store, args)
        if status != "OK":
            return status
        history.push(entry)
        return "OK"
    if verb == "UNDO":
        if len(args) != 0:
            return "ERR ARGS"
        code = history.undo(store)
        if code is not None:
            return code
        return "OK"
    if verb == "QUERY":
        return query.run_query(store, args)
    if verb == "RANK":
        return ranking.run_rank(store, args)
    if verb == "STATS":
        return analytics.run_stats(store, args)
    return "ERR CMD"


def main(argv):
    """Read every line, skip blanks, stop on EOF or QUIT."""
    store = Store()
    history = History()
    data = sys.stdin.read()
    lines = data.split("\n")
    for raw in lines:
        line = raw.strip()
        if line == "":
            continue
        tokens = tokenize(line)
        if len(tokens) == 0:
            continue
        verb = tokens[0]
        if verb == "QUIT" or verb == "EOF":
            break
        out = dispatch(store, history, tokens)
        if out == "":
            continue
        print(out)
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv))
