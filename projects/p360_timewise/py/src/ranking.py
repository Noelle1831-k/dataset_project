"""Score ranking and greedy capacity planning."""

import parser
import store


def score_of(task):
    """Exact integer urgency score, higher means more urgent."""
    return task["priority"] * 10000 - task["deadline"]


def ranked_tasks(db, limit):
    """All tasks ordered by score descending then id ascending."""
    tasks = store.ordered_tasks(db)
    tasks.sort(key=lambda task: (-score_of(task), task["id"]))
    if limit < len(tasks):
        return tasks[:limit]
    return tasks


def candidate_tasks(db):
    """TODO tasks in planning order: priority desc, deadline asc, id asc."""
    candidates = []
    for task in store.ordered_tasks(db):
        if task["status"] == "TODO":
            candidates.append(task)
    candidates.sort(key=lambda task: (-task["priority"], task["deadline"], task["id"]))
    return candidates


def handle_rank(db, args):
    """Validate RANK and emit the ordered slice."""
    if len(args) != 1:
        return ["ERR ARG"]
    limit = parser.parse_int(args[0])
    if not parser.in_range(limit, 1, 1000000):
        return ["ERR ARG"]
    tasks = ranked_tasks(db, limit)
    lines = ["RANK " + str(len(tasks))]
    rank = 0
    for task in tasks:
        rank += 1
        row = ["ITEM", str(rank), str(task["id"])]
        row.append(str(task["priority"]))
        row.append(str(task["duration"]))
        row.append(str(task["deadline"]))
        row.append(str(score_of(task)))
        row.append(task["title"])
        lines.append(" ".join(row))
    return lines


def handle_plan(db, args):
    """Pack TODO tasks into a capacity window without backtracking."""
    if len(args) != 1:
        return ["ERR ARG"]
    capacity = parser.parse_int(args[0])
    if not parser.in_range(capacity, 0, 100000):
        return ["ERR ARG"]
    scheduled = []
    used = 0
    skipped = 0
    for task in candidate_tasks(db):
        if used + task["duration"] <= capacity:
            used += task["duration"]
            scheduled.append(task)
        else:
            skipped += 1
    lines = ["PLAN " + str(len(scheduled)) + " " + str(used) + " " + str(skipped)]
    for task in scheduled:
        row = ["ITEM", str(task["id"]), str(task["priority"])]
        row.append(str(task["duration"]))
        row.append(str(task["deadline"]))
        row.append(task["title"])
        lines.append(" ".join(row))
    return lines
