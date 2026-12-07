"""Command router and stdin/stdout execution loop."""

import sys

from analytics import audit_summary
from history import UndoStack
from mutations import cmd_asset, cmd_patch, cmd_vuln
from parser import parse_bounded, tokenize
from query import list_findings
from ranking import rank_assets
from store import Store


def dispatch(store, hist, tokens):
    cmd = tokens[0]
    args = tokens[1:]
    if cmd == "ASSET":
        return [cmd_asset(store, hist, args)]
    if cmd == "VULN":
        return [cmd_vuln(store, hist, args)]
    if cmd == "PATCH":
        return [cmd_patch(store, hist, args)]
    if cmd == "UNDO":
        if len(args) != 0:
            return ["ERR SYNTAX"]
        return [hist.undo(store)]
    if cmd == "LIST":
        if len(args) != 1:
            return ["ERR SYNTAX"]
        min_sev = parse_bounded(args[0], 0, 4)
        if min_sev is None:
            return ["ERR ARG"]
        return list_findings(store, min_sev)
    if cmd == "RANK":
        if len(args) != 1:
            return ["ERR SYNTAX"]
        k = parse_bounded(args[0], 1, 1000000)
        if k is None:
            return ["ERR ARG"]
        return rank_assets(store, k)
    if cmd == "AUDIT":
        if len(args) != 0:
            return ["ERR SYNTAX"]
        return [audit_summary(store)]
    return ["ERR SYNTAX"]


def run(stream):
    store = Store()
    hist = UndoStack()
    for raw in stream:
        tokens = tokenize(raw.rstrip("\n"))
        if len(tokens) == 0:
            continue
        if tokens[0] == "QUIT":
            break
        lines = dispatch(store, hist, tokens)
        for line in lines:
            print(line)


if __name__ == "__main__":
    run(sys.stdin)
