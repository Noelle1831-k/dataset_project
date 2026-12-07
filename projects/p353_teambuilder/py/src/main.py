"""TeamBuilder CLI: command router and stdin -> stdout execution loop."""

import sys

from analytics import stats_line
from history import log_lines, undo
from mutations import HANDLERS
from parser import parse_int, tokenize
from query import list_lines, show_lines
from ranking import rank_lines
from store import CAPACITY, MAX_BUDGET, make_state, reset_state

SUBCOMMANDS = ("LIST", "SHOW", "TOP", "STATS", "HISTORY")


def handle_init(state, args):
    if len(args) != 1:
        return ["ERR SYNTAX"]
    budget = parse_int(args[0], 0, MAX_BUDGET)
    if budget is None:
        return ["ERR RANGE"]
    reset_state(state, budget)
    return ["OK INIT budget=%d" % budget]


def handle_state(state, args):
    if len(args) < 1:
        return ["ERR SYNTAX"]
    sub = args[0]
    rest = args[1:]
    if sub == "LIST":
        return list_lines(state, rest)
    if sub == "SHOW":
        return show_lines(state, rest)
    if sub == "STATS":
        if len(rest) != 0:
            return ["ERR SYNTAX"]
        return [stats_line(state)]
    if sub == "HISTORY":
        if len(rest) != 0:
            return ["ERR SYNTAX"]
        return log_lines(state)
    if sub == "TOP":
        if len(rest) != 1:
            return ["ERR SYNTAX"]
        limit = parse_int(rest[0], 1, CAPACITY)
        if limit is None:
            return ["ERR RANGE"]
        return rank_lines(state, limit)
    return ["ERR SYNTAX"]


def handle_undo(state, args):
    if len(args) != 0:
        return ["ERR SYNTAX"]
    replayed = undo(state)
    if replayed is None:
        return ["ERR UNDO"]
    return ["OK UNDO %s %s" % (replayed[0], replayed[1])]


def dispatch(state, tokens):
    cmd = tokens[0]
    args = tokens[1:]
    if cmd == "INIT":
        return handle_init(state, args)
    if cmd == "STATE":
        return handle_state(state, args)
    if cmd == "UNDO":
        return handle_undo(state, args)
    handler = HANDLERS.get(cmd)
    if handler is None:
        return ["ERR SYNTAX"]
    return handler(state, args)


def run(lines):
    state = make_state()
    for raw in lines:
        tokens = tokenize(raw)
        if not tokens:
            continue
        if tokens[0] == "QUIT":
            break
        for line in dispatch(state, tokens):
            print(line)
    return 0


def main():
    return run(sys.stdin)


if __name__ == "__main__":
    sys.exit(main())
