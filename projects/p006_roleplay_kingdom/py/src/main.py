"""stdin -> stdout command router and execution loop for Roleplay Kingdom."""

import sys

from parser import is_blank, parse_int_code, tokenize
from store import State
from history import History
from mutations import do_init, do_build, do_recruit, do_raid, do_tick
from query import select, build_row, parse_filter
from ranking import render
from analytics import summarize

JOURNALED = ("BUILD", "RECRUIT", "RAID", "TICK")


def report(state, args):
    """Dispatch the REPORT family of read-only queries."""
    if len(args) == 0:
        return "ERR SUBCOMMAND"
    sub = args[0]
    rest = args[1:]
    if sub == "STATE":
        if len(rest) != 0:
            return "ERR ARGS"
        return "STATE {} {} {} {} {} {} {} {} {} {}".format(
            state.turn, state.gold, state.food, state.wood, state.stone,
            state.army, state.count(), state.wins, state.territories,
            state.prestige())
    if sub == "TOP":
        if len(rest) != 1:
            return "ERR ARGS"
        limit, code = parse_int_code(rest[0], 1, 256)
        if code != "":
            return code
        return render(state, limit)
    if sub == "QUERY":
        kind, floor, code = parse_filter(rest)
        if code != "":
            return code
        rows = select(state, kind, floor)
        lines = []
        for structure in rows:
            lines.append(build_row(structure, state.turn))
        lines.append("COUNT {}".format(len(rows)))
        return "\n".join(lines)
    if sub == "STATS":
        if len(rest) != 0:
            return "ERR ARGS"
        return summarize(state)
    return "ERR SUBCOMMAND"


def handle(state, journal, tokens):
    """Route one already tokenized command line."""
    verb = tokens[0]
    args = tokens[1:]
    if verb == "INIT":
        journal.clear()
        return do_init(state, args)
    if not state.initialized:
        return "ERR NO_INIT"
    if verb in JOURNALED:
        journal.push(state)
        if verb == "BUILD":
            return do_build(state, args)
        if verb == "RECRUIT":
            return do_recruit(state, args)
        if verb == "RAID":
            return do_raid(state, args)
        return do_tick(state, args)
    if verb == "UNDO":
        if len(args) != 0:
            return "ERR ARGS"
        if not journal.undo(state):
            return "ERR NO_HISTORY"
        return "OK UNDO {}".format(state.turn)
    if verb == "REPORT":
        return report(state, args)
    return "ERR UNKNOWN_COMMAND"


def run(stream):
    """Consume the stream line by line, printing exactly one block per command."""
    state = State()
    journal = History()
    for raw in stream:
        if is_blank(raw):
            continue
        tokens = tokenize(raw)
        if tokens[0] == "QUIT":
            break
        print(handle(state, journal, tokens))
    return 0


def main():
    """Process entry point: exit status is always 0, even after errors."""
    return run(sys.stdin)


if __name__ == "__main__":
    sys.exit(main())
