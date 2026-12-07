"""Arena Mayhem CLI entry point: stdin line protocol dispatcher."""

import sys

from parser import CmdError, split_tokens, parse_bounded, require_arity
import analytics
import history as history_mod
import mutations
import query
from store import Arena

MAX_DIM = 64


def do_state(arena):
    return ["OK STATE %d %d %d %d %d %d" % (
        arena.tick,
        len(arena.fighters),
        arena.alive_count(),
        arena.sum_hp(),
        arena.sum_armor(),
        arena.kills,
    )]


def run_line(arena, hist, tokens):
    cmd = tokens[0]
    args = tokens[1:]
    if cmd == "INIT":
        require_arity(args, 2)
        width = parse_bounded(args[0], 1, MAX_DIM)
        height = parse_bounded(args[1], 1, MAX_DIM)
        arena.reset(width, height)
        hist.clear()
        return ["OK INIT %d %d" % (width, height)]
    if cmd == "ADD":
        return mutations.do_add(arena, hist, args)
    if cmd == "MOVE":
        return mutations.do_move(arena, hist, args)
    if cmd == "ATTACK":
        return mutations.do_attack(arena, hist, args)
    if cmd == "PICKUP":
        return mutations.do_pickup(arena, hist, args)
    if cmd == "UNDO":
        return history_mod.do_undo(arena, hist, args)
    if cmd == "QUERY":
        return query.do_query(arena, args)
    if cmd == "STATE":
        require_arity(args, 0)
        return do_state(arena)
    if cmd == "STATS":
        require_arity(args, 0)
        return analytics.do_stats(arena)
    raise CmdError("CMD")


def main():
    arena = Arena()
    hist = history_mod.History()
    for raw in sys.stdin:
        tokens = split_tokens(raw)
        if len(tokens) == 0:
            continue
        cmd = tokens[0]
        if cmd == "QUIT":
            if len(tokens) != 1:
                print("ERR SYNTAX")
                continue
            print("OK BYE")
            return 0
        if cmd != "INIT" and not arena.ready:
            print("ERR STATE")
            continue
        try:
            for line in run_line(arena, hist, tokens):
                print(line)
        except CmdError as err:
            print("ERR " + err.code)
        except Exception:
            print("ERR CMD")
    return 0


if __name__ == "__main__":
    sys.exit(main())
