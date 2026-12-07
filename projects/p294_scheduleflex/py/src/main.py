"""Command router and stdin -> stdout execution loop."""

import sys

import analytics
import history
import mutations
import parser
import query
import ranking
import store

MAX_MINUTE = 1000000
MAX_CLOCK = 1440


def handle_add(st, tokens):
    if not parser.arity(tokens, 5):
        return "SYNTAX"
    tid = tokens[1]
    title = tokens[2]
    if not parser.is_valid_id(tid) or not parser.is_valid_title(title):
        return "ARG"
    priority = parser.parse_int(tokens[3], 1, 5)
    duration = parser.parse_int(tokens[4], 1, MAX_CLOCK)
    deadline = parser.parse_int(tokens[5], 0, MAX_MINUTE)
    if priority is None or duration is None or deadline is None:
        return "ARG"
    err = mutations.add_task(st, tid, title, priority, duration, deadline)
    if len(err) != 0:
        return err
    print("OK ADD " + tid)
    return ""


def handle_sched(st, tokens):
    if not parser.arity(tokens, 2):
        return "SYNTAX"
    tid = tokens[1]
    start = parser.parse_int(tokens[2], 0, MAX_MINUTE)
    if not parser.is_valid_id(tid) or start is None:
        return "ARG"
    err = mutations.place_task(st, tid, start, "SCHED")
    if len(err) != 0:
        return err
    task = store.find_task(st, tid)
    print("OK SCHED %s %d %d" % (tid, start, start + task.duration))
    overrun = mutations.overrun_minutes(task)
    if overrun > 0:
        print("LATE %s %d" % (tid, overrun))
    return ""


def handle_auto(st, tokens):
    if not parser.arity(tokens, 1):
        return "SYNTAX"
    tid = tokens[1]
    if not parser.is_valid_id(tid):
        return "ARG"
    task = store.find_task(st, tid)
    if task is None:
        return "NOENT"
    if task.start >= 0:
        return "STATE"
    slot = ranking.find_earliest_slot(st, task)
    if slot < 0:
        return "FULL"
    err = mutations.place_task(st, tid, slot, "AUTO")
    if len(err) != 0:
        return err
    print("OK AUTO %s %d %d" % (tid, slot, slot + task.duration))
    return ""


def handle_query(st, tokens):
    if not parser.arity(tokens, 2):
        return "SYNTAX"
    low = parser.parse_int(tokens[1], 0, MAX_MINUTE)
    high = parser.parse_int(tokens[2], 0, MAX_MINUTE)
    if low is None or high is None or low > high:
        return "ARG"
    rows = query.range_query(st, low, high)
    print("Q %d" % len(rows))
    for task in rows:
        print("Q %s %d %d %d" % (task.tid, task.start, task.start + task.duration, task.priority))
    return ""


def handle_rank(st, tokens):
    if not parser.arity(tokens, 1):
        return "SYNTAX"
    want = parser.parse_int(tokens[1], 1, 1000)
    if want is None:
        return "ARG"
    rows = ranking.rank_pending(st, want)
    print("R %d" % len(rows))
    for pos, task, score in rows:
        print("R %d %s %d" % (pos, task.tid, score))
    return ""


def handle_hours(st, tokens):
    if not parser.arity(tokens, 2):
        return "SYNTAX"
    open_min = parser.parse_int(tokens[1], 0, MAX_CLOCK)
    close_min = parser.parse_int(tokens[2], 0, MAX_CLOCK)
    if open_min is None or close_min is None:
        return "ARG"
    err = mutations.set_hours(st, open_min, close_min)
    if len(err) != 0:
        return err
    print("OK HOURS %d %d" % (open_min, close_min))
    return ""


def handle_break(st, tokens):
    if not parser.arity(tokens, 2):
        return "SYNTAX"
    start = parser.parse_int(tokens[1], 0, MAX_CLOCK)
    end = parser.parse_int(tokens[2], 0, MAX_CLOCK)
    if start is None or end is None:
        return "ARG"
    err = mutations.add_break(st, start, end)
    if len(err) != 0:
        return err
    print("OK BREAK %d %d" % (start, end))
    return ""


def handle(st, tokens):
    cmd = tokens[0]
    if cmd == "ADD":
        return handle_add(st, tokens)
    if cmd == "DEL":
        if not parser.arity(tokens, 1):
            return "SYNTAX"
        if not parser.is_valid_id(tokens[1]):
            return "ARG"
        err = mutations.delete_task(st, tokens[1])
        if len(err) != 0:
            return err
        print("OK DEL " + tokens[1])
        return ""
    if cmd == "SCHED":
        return handle_sched(st, tokens)
    if cmd == "AUTO":
        return handle_auto(st, tokens)
    if cmd == "QUERY":
        return handle_query(st, tokens)
    if cmd == "RANK":
        return handle_rank(st, tokens)
    if cmd == "HOURS":
        return handle_hours(st, tokens)
    if cmd == "BREAK":
        return handle_break(st, tokens)
    if cmd == "STATS":
        if not parser.arity(tokens, 0):
            return "SYNTAX"
        print(analytics.stats_line(st))
        return ""
    if cmd == "UNDO":
        if not parser.arity(tokens, 0):
            return "SYNTAX"
        undone = history.undo(st)
        if len(undone) == 0:
            return "EMPTY"
        print("OK UNDO " + undone)
        return ""
    return "SYNTAX"


def run():
    st = store.new_store()
    for raw in sys.stdin:
        tokens = parser.tokenize(raw)
        if len(tokens) == 0:
            continue
        if tokens[0] == "QUIT" or tokens[0] == "EOF":
            return 0
        err = handle(st, tokens)
        if len(err) != 0:
            print("ERR " + err)
    return 0


if __name__ == "__main__":
    sys.exit(run())
