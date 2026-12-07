"""Filtered listing and range scans over the task store."""

import parser
import store


def matches(task, status, low, high):
    """Predicate combining status and inclusive priority bounds."""
    if status != "ALL" and task["status"] != status:
        return False
    if task["priority"] < low or task["priority"] > high:
        return False
    return True


def filter_tasks(db, status, low, high):
    """Collect matching tasks in ascending id order."""
    result = []
    for task_id in store.sort_ids(db):
        task = store.get_task(db, task_id)
        if task is None:
            continue
        if matches(task, status, low, high):
            result.append(task)
    return result


def handle_query(db, args):
    """Validate QUERY arguments and format the response lines."""
    if len(args) != 3:
        return ["ERR ARG"]
    status = parser.parse_status(args[0])
    low = parser.parse_int(args[1])
    high = parser.parse_int(args[2])
    if status is None or not parser.in_range(low, 1, 5):
        return ["ERR ARG"]
    if not parser.in_range(high, 1, 5) or low > high:
        return ["ERR ARG"]
    hits = filter_tasks(db, status, low, high)
    lines = ["QUERY " + str(len(hits))]
    for task in hits:
        row = ["ITEM", str(task["id"]), str(task["priority"])]
        row.append(str(task["duration"]))
        row.append(str(task["deadline"]))
        row.append(task["status"])
        row.append(task["title"])
        lines.append(" ".join(row))
    return lines
