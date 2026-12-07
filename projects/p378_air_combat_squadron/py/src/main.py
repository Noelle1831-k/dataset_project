"""Command router and stdin -> stdout execution loop."""

import sys

from parser import tokenize, parse_int, parse_word
from store import Squadron, MAX_CREDITS, MAX_FUEL
from mutations import cmd_add, cmd_upgrade, cmd_mission
from history import History, cmd_undo
from query import cmd_query
from ranking import cmd_rank
from analytics import cmd_stats


def cmd_init(sq, args, hist):
    """INIT <name> <credits> <fuel> — rebuild a fresh squadron."""
    if len(args) != 4:
        return "ERR ARG"
    name = parse_word(args[1], 20)
    credits = parse_int(args[2], 0, MAX_CREDITS)
    fuel = parse_int(args[3], 0, MAX_FUEL)
    if name is None or credits is None or fuel is None:
        return "ERR ARG"
    hist.clear()
    sq.reset(name, credits, fuel)
    return "OK INIT %s %d %d" % (name, credits, fuel)


def cmd_state(sq):
    """STATE — compact snapshot of the live squadron."""
    if not sq.active:
        return "ERR NO_INIT"
    return "OK STATE %s %d %d %d %d %d" % (
        sq.name,
        sq.credits,
        sq.fuel,
        sq.turn,
        sq.count(),
        sq.total_power(),
    )


def dispatch(sq, hist, args):
    """Translate one token list into exactly one protocol line group."""
    name = args[0].upper()
    if name == "INIT":
        return cmd_init(sq, args, hist)
    if name == "ADD":
        return cmd_add(sq, args, hist)
    if name == "UPGRADE":
        return cmd_upgrade(sq, args, hist)
    if name == "MISSION":
        return cmd_mission(sq, args, hist)
    if name == "UNDO":
        if len(args) != 1:
            return "ERR ARG"
        return cmd_undo(sq, hist)
    if name == "RANK":
        return cmd_rank(sq, args)
    if name == "QUERY":
        return cmd_query(sq, args)
    if name == "STATS":
        if len(args) != 1:
            return "ERR ARG"
        return cmd_stats(sq)
    if name == "STATE":
        if len(args) != 1:
            return "ERR ARG"
        return cmd_state(sq)
    return "ERR CMD"


def main():
    sq = Squadron()
    hist = History()
    for raw in sys.stdin:
        line = raw.strip()
        if len(line) == 0:
            continue
        args = tokenize(line)
        if len(args) == 0:
            continue
        if args[0].upper() == "QUIT":
            break
        output = dispatch(sq, hist, args)
        if output is not None:
            print(output)
    return 0


if __name__ == "__main__":
    sys.exit(main())
