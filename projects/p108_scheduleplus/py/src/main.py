"""Command router and stdin-to-stdout execution loop."""

import sys

from parser import tokenize, parse_int, check_window
from store import TaskStore
from history import HistoryStack
from mutations import do_add, do_update, do_delete, do_undo
from query import list_window, conflict_pairs
from ranking import rank_topk, score_of, plan_window
from analytics import stats_line


def handle_list(store, args):
    if len(args) != 2:
        return ["ERR ARG"]
    start = parse_int(args[0])
    end = parse_int(args[1])
    if start is None or end is None:
        return ["ERR PARSE"]
    if not check_window(start, end):
        return ["ERR RANGE"]
    rows = list_window(store, start, end)
    out = ["LIST %d" % len(rows)]
    for task in rows:
        end = task["start"] + task["duration"]
        out.append("TASK %s %s %d %d %d" % (
            task["id"], task["title"], task["priority"], task["start"], end))
    return out


def handle_rank(store, args):
    if len(args) != 1:
        return ["ERR ARG"]
    k = parse_int(args[0])
    if k is None:
        return ["ERR PARSE"]
    if k < 1 or k > 1000:
        return ["ERR RANGE"]
    rows = rank_topk(store, k)
    out = ["RANK %d" % len(rows)]
    pos = 1
    for task in rows:
        out.append("TOP %d %s %d" % (pos, task["id"], score_of(task)))
        pos += 1
    return out


def handle_plan(store, args):
    if len(args) != 2:
        return ["ERR ARG"]
    start = parse_int(args[0])
    end = parse_int(args[1])
    if start is None or end is None:
        return ["ERR PARSE"]
    if not check_window(start, end):
        return ["ERR RANGE"]
    total, chosen = plan_window(store, start, end)
    ids = ",".join([task["id"] for task in chosen])
    return ["PLAN %d %d %s" % (total, len(chosen), ids)]


def dispatch(store, hist, cmd, args):
    if cmd == "ADD":
        return do_add(store, hist, args)
    if cmd == "UPDATE":
        return do_update(store, hist, args)
    if cmd == "DEL":
        return do_delete(store, hist, args)
    if cmd == "UNDO":
        return do_undo(store, hist)
    if cmd == "LIST":
        return handle_list(store, args)
    if cmd == "RANK":
        return handle_rank(store, args)
    if cmd == "CONFLICT":
        pairs = conflict_pairs(store)
        out = ["CONFLICT %d" % len(pairs)]
        for left, right in pairs:
            out.append("PAIR %s %s" % (left, right))
        return out
    if cmd == "STATS":
        return stats_line(store)
    if cmd == "PLAN":
        return handle_plan(store, args)
    return ["ERR CMD"]


def run(text):
    store = TaskStore()
    hist = HistoryStack()
    out = []
    for raw in text.splitlines():
        toks = tokenize(raw)
        if not toks:
            continue
        if toks[0] == "QUIT":
            break
        try:
            lines = dispatch(store, hist, toks[0], toks[1:])
        except Exception:
            lines = ["ERR STATE"]
        for line in lines:
            out.append(line)
    return out


def main():
    text = sys.stdin.read()
    for line in run(text):
        print(line)


if __name__ == "__main__":
    main()
