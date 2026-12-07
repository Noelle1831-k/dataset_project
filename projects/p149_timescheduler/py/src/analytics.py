"""Aggregate productivity counters and deterministic report formatting."""

import query


def median_duration(tasks):
    if len(tasks) == 0:
        return 0
    values = sorted(task["duration"] for task in tasks)
    return values[(len(values) - 1) // 2]


def utilization_bps(state):
    if not state["has_plan"]:
        return 0
    width = state["last_end"] - state["last_start"]
    if width <= 0:
        return 0
    return state["last_used"] * 10000 // width


def build_stats(state):
    tasks = state["tasks"]
    total = len(tasks)
    pending = len(query.pending_tasks(state))
    done = len(query.done_tasks(state))
    scheduled = query.count_scheduled(state)
    minutes = sum(task["duration"] for task in tasks)
    average = minutes // total if total > 0 else 0
    median = median_duration(tasks)
    utilization = utilization_bps(state)
    return (total, pending, done, scheduled, minutes,
            average, median, utilization)


def stats_command(state, tokens):
    if len(tokens) != 1:
        return ["ERR ARG"]
    values = build_stats(state)
    line = "STATS %d %d %d %d %d %d %d %d" % values
    return [line]
