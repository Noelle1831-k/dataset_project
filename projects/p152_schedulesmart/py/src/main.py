"""stdin -> stdout command dispatcher for the ScheduleSmart engine."""

import sys

from analytics import stats_lines
from history import History
from mutations import cmd_add, cmd_delete, cmd_undo, cmd_update
from parser import in_range, parse_int, split_tokens
from ranking import plan, ranked
from store import Store


def plan_lines(items):
    assignments, late, used_days = plan(items)
    lines = ["SCHED %d %d %d" % (len(assignments), len(late), used_days)]
    for day, start, end, tid in assignments:
        lines.append("A %s %d %d %d" % (tid, day, start, end))
    for task in late:
        lines.append("L %s %d" % (task.tid, task.deadline))
    return lines


def rank_lines(items, limit):
    pairs = ranked(items, limit)
    lines = ["RANK %d" % len(pairs)]
    position = 1
    for score, tid in pairs:
        lines.append("%d %s %d" % (position, tid, score))
        position += 1
    return lines


def dispatch(store, history, tokens):
    verb = tokens[0]
    args = tokens[1:]
    if verb == "ADD":
        return cmd_add(store, history, args)
    if verb == "UPD":
        return cmd_update(store, history, args)
    if verb == "DEL":
        return cmd_delete(store, history, args)
    if verb == "UNDO":
        return cmd_undo(store, history, args)
    if verb == "SCHED":
        if len(args) != 0:
            return ["ERR SYNTAX"]
        return plan_lines(store.items)
    if verb == "RANK":
        if len(args) != 1:
            return ["ERR SYNTAX"]
        limit = parse_int(args[0])
        if limit is None:
            return ["ERR ARG"]
        if not in_range(limit, 1, 1000):
            return ["ERR RANGE"]
        return rank_lines(store.items, limit)
    if verb == "STATS":
        if len(args) != 0:
            return ["ERR SYNTAX"]
        return stats_lines(store.items)
    return ["ERR SYNTAX"]


def run():
    store = Store()
    history = History()
    for raw in sys.stdin:
        tokens = split_tokens(raw)
        if len(tokens) == 0:
            continue
        if tokens[0] == "QUIT":
            break
        for line in dispatch(store, history, tokens):
            print(line)
    return 0


if __name__ == "__main__":
    sys.exit(run())
