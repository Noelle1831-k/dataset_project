"""stdin-to-stdout command router for the character development planner."""

import sys

from parser import parse_command
from store import PlannerState
from history import History
from mutations import cmd_init, cmd_add, cmd_plan
from query import cmd_list
from ranking import cmd_top
from analytics import cmd_stats


def dispatch(state, history, verb, args):
    if verb == "INIT":
        return cmd_init(state, history, args)
    if verb == "ADD":
        return cmd_add(state, history, args)
    if verb == "PLAN":
        return cmd_plan(state, history, args)
    if verb == "UNDO":
        if len(args) != 0:
            return "ERR ARGS"
        label = history.undo(state)
        if label is None:
            return "ERR EMPTY"
        return "OK UNDO %s" % label
    if verb == "LIST":
        return cmd_list(state, args)
    if verb == "TOP":
        return cmd_top(state, args)
    if verb == "STATS":
        return cmd_stats(state, args)
    return "ERR CMD"


def run(lines):
    state = PlannerState()
    history = History()
    for line in lines:
        parsed = parse_command(line)
        if parsed is None:
            continue
        verb, args = parsed
        if verb == "QUIT":
            break
        result = dispatch(state, history, verb, args)
        if result:
            print(result)
    return 0


def main():
    return run(sys.stdin)


if __name__ == "__main__":
    raise SystemExit(main())
