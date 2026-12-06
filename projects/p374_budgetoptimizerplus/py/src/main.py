"""Line-protocol dispatcher and stdin/stdout execution loop."""

import sys

from parser import split_line
from store import State
from history import History
from mutations import cmd_setup, cmd_add, cmd_upd, cmd_del, cmd_budget, cmd_goal
from mutations import cmd_save, cmd_undo
from query import report_list
from ranking import report_rank
from analytics import report_stats, report_goals, report_rec

def dispatch_report(state, args):
    if not state.initialized:
        return ["ERR NOINIT"]
    if len(args) == 0:
        return ["ERR ARGS"]
    mode = args[0]
    rest = args[1:]
    if mode == "LIST":
        return report_list(state, rest)
    if mode == "RANK":
        return report_rank(state, rest)
    if mode == "STATS":
        if len(rest) != 0:
            return ["ERR ARGS"]
        return report_stats(state)
    if mode == "GOALS":
        if len(rest) != 0:
            return ["ERR ARGS"]
        return report_goals(state)
    if mode == "REC":
        if len(rest) != 0:
            return ["ERR ARGS"]
        return report_rec(state)
    return ["ERR MODE"]

def dispatch(state, history, tokens):
    verb = tokens[0]
    args = tokens[1:]
    if verb == "SETUP":
        return cmd_setup(state, args)
    if verb == "ADD":
        return cmd_add(state, history, args)
    if verb == "UPD":
        return cmd_upd(state, history, args)
    if verb == "DEL":
        return cmd_del(state, history, args)
    if verb == "BUDGET":
        return cmd_budget(state, history, args)
    if verb == "GOAL":
        return cmd_goal(state, history, args)
    if verb == "SAVE":
        return cmd_save(state, history, args)
    if verb == "UNDO":
        return cmd_undo(state, history, args)
    if verb == "REPORT":
        return dispatch_report(state, args)
    return ["ERR UNKNOWN"]

def main():
    state = State()
    history = History()
    for raw_line in sys.stdin:
        tokens = split_line(raw_line)
        if len(tokens) == 0:
            continue
        if tokens[0] == "QUIT":
            break
        for line in dispatch(state, history, tokens):
            print(line)
    return 0

if __name__ == "__main__":
    sys.exit(main())
