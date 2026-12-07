"""Command dispatcher and stdin/stdout execution loop for the planner engine."""

import sys

import analytics
import history as hist
import mutations
import parser
import query
import ranking
import store as model

PLAN_LIMIT = 1000000


def handle_plan(state, args):
    if len(args) != 4:
        return "ERR ARG"
    src = args[0]
    dst = args[1]
    if not parser.is_code(src) or not parser.is_code(dst):
        return "ERR ARG"
    max_min, s1 = parser.parse_bounded(args[2], 0, PLAN_LIMIT)
    budget, s2 = parser.parse_bounded(args[3], 0, PLAN_LIMIT)
    if s1 == 1 or s2 == 1:
        return "ERR ARG"
    if s1 == 2 or s2 == 2:
        return "ERR RANGE"
    return query.plan_trip(state, src, dst, max_min, budget)


def handle_rank(state, args):
    if len(args) != 2:
        return "ERR ARG"
    token = args[0].upper()
    mode = "ALL" if token == "ALL" else parser.parse_mode(token)
    if mode is None:
        return "ERR MODE"
    limit, status = parser.parse_bounded(args[1], 0, PLAN_LIMIT)
    if status == 1:
        return "ERR ARG"
    if status == 2:
        return "ERR RANGE"
    return ranking.rank_command(state, mode, limit)


def handle_stats(state, args):
    if len(args) != 1:
        return "ERR ARG"
    token = args[0].upper()
    mode = "ALL" if token == "ALL" else parser.parse_mode(token)
    if mode is None:
        return "ERR MODE"
    return analytics.stats_command(state, mode)


def handle_undo(state, args):
    if len(args) != 0:
        return "ERR ARG"
    return hist.undo(state)


def handle_hist(state, args):
    if len(args) != 0:
        return "ERR ARG"
    return state.history.describe()


def dispatch(state, tokens):
    cmd = tokens[0].upper()
    args = tokens[1:]
    if cmd == "ADD":
        return mutations.add_route(state, state.history, args)
    if cmd == "UPD":
        return mutations.update_route(state, state.history, args)
    if cmd == "DEL":
        return mutations.delete_route(state, state.history, args)
    if cmd == "PLAN":
        return handle_plan(state, args)
    if cmd == "RANK":
        return handle_rank(state, args)
    if cmd == "STATS":
        return handle_stats(state, args)
    if cmd == "UNDO":
        return handle_undo(state, args)
    if cmd == "HIST":
        return handle_hist(state, args)
    return "ERR CMD"


def run(lines):
    state = model.Store()
    output = []
    stopping = False
    for raw in lines:
        if stopping:
            break
        tokens = parser.split_line(raw)
        if not tokens:
            continue
        if tokens[0].upper() == "QUIT":
            stopping = True
            continue
        output.append(dispatch(state, tokens))
    return output


def main():
    lines = sys.stdin.read().splitlines()
    for line in run(lines):
        print(line)
    return 0


if __name__ == "__main__":
    sys.exit(main())
