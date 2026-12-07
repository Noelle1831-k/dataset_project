"""Command router and stdin -> stdout execution loop."""

import sys

import analytics
import history
import mutations
import parser
import query
import ranking
import store


def dispatch(state, fields):
    name = fields[0].upper()
    args = fields[1:]
    if name == "INIT":
        return mutations.cmd_init(state, args)
    if name == "BUILD":
        return mutations.cmd_build(state, args)
    if name == "UPGRADE":
        return mutations.cmd_upgrade(state, args)
    if name == "MOVE":
        return mutations.cmd_move(state, args)
    if name == "ENGAGE":
        return mutations.cmd_engage(state, args)
    if name == "UNDO":
        if args:
            return ["ERR SYNTAX"]
        undone = history.undo(state)
        if undone is None:
            return ["ERR EMPTY"]
        return ["OK UNDO %s" % undone]
    if name == "QUERY":
        return query.cmd_query(state, args)
    if name == "RANK":
        return ranking.cmd_rank(state, args)
    if name == "STATS":
        return analytics.cmd_stats(state, args)
    return ["ERR SYNTAX"]


def run(lines):
    state = store.Armada()
    for raw in lines:
        fields = parser.tokenize(raw)
        if fields is None:
            print("ERR SYNTAX")
            continue
        if not fields:
            continue
        name = fields[0].upper()
        if name == "QUIT":
            break
        if not state.ready and name != "INIT":
            print("ERR INIT")
            continue
        for out in dispatch(state, fields):
            print(out)
    return 0


def main():
    return run(sys.stdin.readlines())


if __name__ == "__main__":
    sys.exit(main())
