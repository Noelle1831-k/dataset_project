"""Deterministic task scoring and multi-key top-K ranking."""

import store


def score(task):
    base = task["prio"] * 1000
    if task["status"] == store.STATUS_DONE:
        base -= 500
    slack = 500 - task["deadline"] // 2
    if slack < 0:
        slack = 0
    bonus = 200 - task["dur"] // 50
    return base + slack + bonus


def order_key(task):
    return (-score(task), -task["prio"], task["deadline"], task["id"])


def ranked(state, limit):
    tasks = store.snapshot(state)
    tasks.sort(key=order_key)
    if limit < len(tasks):
        tasks = tasks[:limit]
    rows = []
    position = 1
    for task in tasks:
        rows.append("%d %s %d" % (position, task["id"], score(task)))
        position += 1
    return rows


def top_k(state, limit):
    rows = ranked(state, limit)
    lines = ["RANK %d" % len(rows)]
    for row in rows:
        lines.append(row)
    return lines


def best_id(state):
    tasks = store.snapshot(state)
    if not tasks:
        return "-"
    tasks.sort(key=order_key)
    return tasks[0]["id"]
