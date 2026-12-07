"""Command router and stdin to stdout execution loop."""

import os
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))

import analytics
import history
import mutations
import parser
import query
import ranking
import store


def dispatch(toks):
    cmd = toks[0]
    if cmd == "ADD":
        return mutations.cmd_add(toks)
    if cmd == "SET":
        return mutations.cmd_set(toks)
    if cmd == "ASSIGN":
        return mutations.cmd_assign(toks)
    if cmd == "LOG":
        return mutations.cmd_log(toks)
    if cmd == "DEL":
        return mutations.cmd_del(toks)
    if cmd == "UNDO":
        return mutations.cmd_undo(toks)
    if cmd == "LIST":
        return query.cmd_list(toks)
    if cmd == "RANK":
        return ranking.cmd_rank(toks)
    if cmd == "STATS":
        return analytics.cmd_stats(toks)
    return "ERR CMD"


def run(stream):
    for raw in stream:
        toks = parser.split_line(raw)
        if not toks:
            continue
        if toks[0] == "QUIT":
            break
        out = dispatch(toks)
        if out is not None:
            print(out)


def main():
    store.reset()
    history.reset()
    run(sys.stdin)
    return 0


if __name__ == "__main__":
    sys.exit(main())
