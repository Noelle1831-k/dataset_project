"""Filtering, status counting and sorted listing helpers."""

import store


def status_name(code):
    if code == store.STATUS_PLANNED:
        return "planned"
    if code == store.STATUS_DONE:
        return "done"
    return "pending"


def format_task(task):
    return "%s %s %d %d %d %d %d" % (
        task["id"],
        status_name(task["status"]),
        task["dur"],
        task["prio"],
        task["deadline"],
        task["start"],
        task["end"],
    )


def count_status(state, code):
    total = 0
    for task in state["tasks"]:
        if task["status"] == code:
            total += 1
    return total


def tasks_with_status(state, code):
    picked = []
    for task in state["tasks"]:
        if task["status"] == code:
            picked.append(task)
    return picked


def collect_sorted(state):
    copies = store.snapshot(state)
    copies.sort(key=lambda task: task["id"])
    return copies


def list_tasks(state):
    tasks = collect_sorted(state)
    lines = ["LIST %d" % len(tasks)]
    for task in tasks:
        lines.append(format_task(task))
    return lines


def planned_intervals(state):
    spans = []
    for task in state["tasks"]:
        if task["status"] == store.STATUS_PLANNED:
            spans.append((task["start"], task["end"]))
    return spans


def find_by_prefix(state, prefix):
    hits = []
    for task in state["tasks"]:
        if task["id"].startswith(prefix):
            hits.append(task["id"])
    hits.sort()
    return hits
