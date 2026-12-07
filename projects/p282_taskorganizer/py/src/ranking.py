"""Deterministic score model, top-K ranking and greedy slot packing."""

from store import status_of


def score_of(task):
    capped = task["dur"]
    if capped > 600:
        capped = 600
    return task["prio"] * 1000 + (100 - task["progress"]) * 3 + (600 - capped)


def rank_tasks(store, limit):
    candidates = []
    index = 0
    while index < len(store.tasks):
        task = store.tasks[index]
        if status_of(task) == "open":
            candidates.append(task)
        index += 1
    ordered = sorted(candidates, key=lambda task: (-score_of(task), task["id"]))
    return ordered[:limit]


def plan_slots(store):
    candidates = []
    for task in store.tasks:
        if status_of(task) == "open":
            candidates.append(task)
    ordered = sorted(candidates, key=lambda task: (task["start"], task["dur"], task["id"]))
    plan = []
    cursor = 0
    for task in ordered:
        effective = task["start"]
        if effective < cursor:
            effective = cursor
        cursor = effective + task["dur"]
        slack = effective - task["start"]
        plan.append((task["id"], effective, cursor, slack))
    return plan
