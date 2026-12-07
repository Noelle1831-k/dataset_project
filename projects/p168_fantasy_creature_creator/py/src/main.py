"""Command router and stdin -> stdout execution loop."""

import sys

import analytics
import history
import mutations
import parser
import query
import ranking
import store


def dispatch(world, toks):
    command = toks[0]
    if command == "INIT":
        return mutations.cmd_init(world, toks)
    if not world.initialized:
        return ["ERR NOINIT"]
    if command == "ADD":
        return mutations.cmd_add(world, toks)
    if command == "UPDATE":
        return mutations.cmd_update(world, toks)
    if command == "DELETE":
        return mutations.cmd_delete(world, toks)
    if command == "UNDO":
        return history.cmd_undo(world, toks)
    if command == "LIST":
        return query.cmd_list(world, toks)
    if command == "TOP":
        return ranking.cmd_top(world, toks)
    if command == "STATS":
        if len(toks) != 1:
            return ["ERR ARGS"]
        return analytics.cmd_stats(world)
    return ["ERR DOMAIN"]


def main():
    world = store.World()
    for line in sys.stdin:
        toks = parser.tokenize(line)
        if not toks:
            continue
        if toks[0] == "QUIT":
            break
        for out_line in dispatch(world, toks):
            print(out_line)
    return 0


if __name__ == "__main__":
    sys.exit(main())
