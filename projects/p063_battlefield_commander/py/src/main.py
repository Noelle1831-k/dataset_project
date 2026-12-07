"""Battlefield Commander stdin-to-stdout command dispatcher."""

import sys

from parser import parse_int, tokenize, fail
from store import new_state
from mutations import init_game, recruit, move_unit, engage
from history import undo
from query import run_query
from ranking import run_top
from analytics import run_stats


def dispatch(state, tokens):
    command = tokens[0]
    args = tokens[1:]
    if command == "INIT":
        return init_game(state, args)
    if command == "RECRUIT":
        return recruit(state, args)
    if command == "MOVE":
        return move_unit(state, args)
    if command == "ENGAGE":
        return engage(state, args)
    if command == "UNDO":
        if len(args) > 1:
            return fail("E_ARGS")
        count = 1
        if args:
            count = parse_int(args[0], 1, 100)
            if count is None:
                return fail("E_ARGS")
        return undo(state, count)
    if command == "QUERY":
        return run_query(state, args)
    if command == "STATS":
        return run_stats(state, args)
    if command == "TOP":
        return run_top(state, args)
    return fail("E_CMD")


def main():
    state = new_state()
    for line in sys.stdin:
        tokens = tokenize(line)
        if not tokens:
            continue
        if tokens[0] == "QUIT":
            if len(tokens) != 1:
                print(fail("E_ARGS"))
                continue
            break
        try:
            result = dispatch(state, tokens)
        except Exception:
            result = fail("E_ARGS")
        if result:
            print(result)
    return 0


if __name__ == "__main__":
    sys.exit(main())
