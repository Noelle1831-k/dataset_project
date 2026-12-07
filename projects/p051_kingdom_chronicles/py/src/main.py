"""Command router and the stdin -> stdout protocol loop."""

import sys

from history import History
from mutations import (
    cmd_attack, cmd_build, cmd_init, cmd_recruit, cmd_research, cmd_tick,
)
from parser import err, keyword, tokenize
from query import dispatch_query
from store import Store


def cmd_undo(store, hist, toks):
    if len(toks) != 1:
        return [err("BAD_SYNTAX")]
    label = hist.undo(store)
    if label is None:
        return [err("EMPTY_HISTORY")]
    return ["OK UNDO " + label + " kingdoms=" + str(store.count())]


def handle(store, hist, line):
    toks = tokenize(line)
    if not toks:
        return []
    verb = toks[0].upper()
    if verb == "INIT":
        return cmd_init(store, hist, toks)
    if verb == "BUILD":
        return cmd_build(store, hist, toks)
    if verb == "RESEARCH":
        return cmd_research(store, hist, toks)
    if verb == "RECRUIT":
        return cmd_recruit(store, hist, toks)
    if verb == "ATTACK":
        return cmd_attack(store, hist, toks)
    if verb == "TICK":
        return cmd_tick(store, hist, toks)
    if verb == "UNDO":
        return cmd_undo(store, hist, toks)
    if verb == "QUERY":
        return dispatch_query(store, toks)
    return [err("UNKNOWN_CMD")]


def run(stream):
    store = Store()
    hist = History()
    lines = []
    for raw in stream:
        toks = tokenize(raw)
        if not toks:
            continue
        if keyword(toks[0]) == "quit":
            break
        lines.extend(handle(store, hist, raw))
    return lines


def main():
    output = run(sys.stdin)
    for line in output:
        print(line)
    return 0


if __name__ == "__main__":
    sys.exit(main())
