"""Aggregate statistics and greedy capacity planning."""

import ranking
import store as store_mod
from parser import is_word, parse_domain


def stats(state, tokens):
    if len(tokens) != 2:
        return ["ERR SYNTAX"]
    now, err = parse_domain(tokens[1], 0, 1000000)
    if err is not None:
        return [err]
    total = 0
    open_count = 0
    active_count = 0
    done_count = 0
    overdue = 0
    progress_sum = 0
    deadlines = []
    for task in state["tasks"]:
        total += 1
        progress_sum += task["progress"]
        deadlines.append(task["deadline"])
        status = store_mod.status_of(task)
        if status == store_mod.STATUS_OPEN:
            open_count += 1
        elif status == store_mod.STATUS_ACTIVE:
            active_count += 1
        else:
            done_count += 1
        if status != store_mod.STATUS_DONE and task["deadline"] < now:
            overdue += 1
    average = 0
    median = 0
    if total > 0:
        average = progress_sum // total
        deadlines.sort()
        median = deadlines[(total - 1) // 2]
    report = "STATS tasks=%d open=%d active=%d done=%d overdue=%d avg_progress=%d median_deadline=%d"
    return [report % (total, open_count, active_count, done_count, overdue, average, median)]


def sched(state, tokens):
    if len(tokens) != 3:
        return ["ERR SYNTAX"]
    if not is_word(tokens[1]):
        return ["ERR ARG"]
    capacity, err = parse_domain(tokens[2], 1, 100000)
    if err is not None:
        return [err]
    items = ranking.candidates(state, tokens[1])
    items.sort(key=ranking.sort_key)
    used = 0
    picked = []
    skipped = []
    for task in items:
        if used + task["effort"] <= capacity:
            used = used + task["effort"]
            picked.append(task)
        else:
            skipped.append(task)
    lines = ["SCHED %s %d %d" % (tokens[1], used, len(skipped))]
    for task in picked:
        lines.append("S %d %d" % (task["id"], task["effort"]))
    for task in skipped:
        lines.append("X %d" % task["id"])
    return lines
