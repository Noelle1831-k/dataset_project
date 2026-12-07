"""Aggregate statistics and greedy deadline scheduling for the tracker."""

import parser
import ranking
import store

MAX_BUDGET = 100000000


def mean_score(scores):
    if len(scores) == 0:
        return 0
    total = 0
    for value in scores:
        total += value
    return total // len(scores)


def median_score(scores):
    if len(scores) == 0:
        return 0
    ordered = sorted(scores)
    mid = len(ordered) // 2
    if len(ordered) % 2 == 1:
        return ordered[mid]
    return (ordered[mid - 1] + ordered[mid]) // 2


def extremes(scores):
    if len(scores) == 0:
        return 0, 0
    return max(scores), min(scores)


def run_stats(store_obj, args):
    if len(args) != 0:
        return "ARG", []
    counts = store_obj.status_counts()
    scores = [ranking.score_of(task) for task in store_obj.tasks]
    spent_total = 0
    estimate_total = 0
    late_count = 0
    for task in store_obj.tasks:
        spent_total += task.spent
        estimate_total += task.estimate
        if task.is_overdue():
            late_count += 1
    high, low = extremes(scores)
    lines = []
    lines.append(
        "STATS total={} done={} active={} open={}".format(
            store_obj.size(), counts[store.STATUS_DONE],
            counts[store.STATUS_ACTIVE], counts[store.STATUS_OPEN]
        )
    )
    lines.append(
        "TIME spent={} est={}".format(spent_total, estimate_total)
    )
    lines.append(
        "EFF avg={} median={} max={} min={}".format(
            mean_score(scores), median_score(scores), high, low
        )
    )
    lines.append("LATE count={}".format(late_count))
    return None, lines


def due_candidates(store_obj, day):
    picked = []
    for task in store_obj.tasks:
        if task.is_finished():
            continue
        if task.deadline > day:
            continue
        picked.append(task)
    return picked


def plan_key(task):
    return (task.deadline, task.estimate, task.tid)


def run_plan(store_obj, args):
    if len(args) != 2:
        return "ARG", []
    day = parser.parse_nonneg(args[0])
    budget = parser.parse_nonneg(args[1])
    if day is None or budget is None or budget > MAX_BUDGET:
        return "ARG", []
    candidates = sorted(due_candidates(store_obj, day), key=plan_key)
    chosen = []
    used = 0
    skipped = 0
    for task in candidates:
        if used + task.estimate > budget:
            skipped += 1
            continue
        used += task.estimate
        chosen.append(task)
    lines = [
        "PLAN day={} budget={} chosen={} used={} skipped={}".format(
            day, budget, len(chosen), used, skipped
        )
    ]
    pos = 0
    cum = 0
    for task in chosen:
        pos += 1
        cum += task.estimate
        lines.append(
            "P {} {} {} {} {}".format(
                pos, task.tid, task.deadline, task.estimate, cum
            )
        )
    lines.append("END")
    return None, lines
