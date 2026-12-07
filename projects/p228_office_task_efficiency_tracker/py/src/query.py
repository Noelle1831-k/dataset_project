"""Filtering, range scans and deterministic listing for tracked tasks."""

import parser
import ranking
import store

WILDCARD = None


def matches_filter(task, category, status):
    if category is not WILDCARD and task.category != category:
        return False
    if status is not WILDCARD and task.status != status:
        return False
    return True


def select_tasks(store_obj, category, status):
    picked = []
    for task in store_obj.tasks:
        if matches_filter(task, category, status):
            picked.append(task)
    return picked


def listing_key(task):
    """Shortest-deadline first, then lexicographic id for stable ties."""
    return (task.deadline, task.tid)


def sort_listing(tasks):
    return sorted(tasks, key=listing_key)


def format_task(task):
    row = [
        "TASK",
        task.tid,
        task.name,
        task.category,
        task.status,
        str(task.deadline),
        str(task.estimate),
        str(task.spent),
        str(task.done_day),
        str(ranking.score_of(task)),
    ]
    return " ".join(row)


def run_list(store_obj, args):
    if len(args) != 2:
        return "ARG", []
    ok_cat, category = parser.parse_filter(args[0])
    ok_status, status = parser.parse_filter(args[1])
    if not ok_cat or not ok_status:
        return "ARG", []
    if status is not WILDCARD and status not in (
        store.STATUS_OPEN, store.STATUS_ACTIVE, store.STATUS_DONE
    ):
        return "ARG", []
    picked = sort_listing(select_tasks(store_obj, category, status))
    lines = ["LIST " + str(len(picked))]
    for task in picked:
        lines.append(format_task(task))
    lines.append("END")
    return None, lines


def count_by_category(store_obj):
    """Aggregate task counts per category for the report footer."""
    buckets = {}
    for task in store_obj.tasks:
        buckets[task.category] = buckets.get(task.category, 0) + 1
    return buckets
