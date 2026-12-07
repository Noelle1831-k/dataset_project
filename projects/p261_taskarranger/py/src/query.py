"""Filtered listing: category, minimum priority and maximum duration scans."""

from parser import CATEGORIES, parse_int, valid_duration


def listing_key(task):
    if task.start >= 0:
        return (0, task.start, task.task_id)
    return (1, 0, task.task_id)


def select(store, category, min_priority, max_duration):
    hits = []
    for task in store.ordered():
        if category != "*" and task.category != category:
            continue
        if task.priority < min_priority:
            continue
        if max_duration > 0 and task.duration > max_duration:
            continue
        hits.append(task)
    hits.sort(key=listing_key)
    return hits


def parse_filter(args):
    """Returns (error, category, min_priority, max_duration)."""
    if len(args) != 3:
        return ("ARGS", None, 0, 0)
    category, prio_token, dur_token = args
    if category != "*" and category not in CATEGORIES:
        return ("CAT", None, 0, 0)
    min_priority = parse_int(prio_token)
    if min_priority is None or min_priority < 0 or min_priority > 5:
        return ("PRIO", None, 0, 0)
    max_duration = parse_int(dur_token)
    if max_duration is None:
        return ("DUR", None, 0, 0)
    if max_duration != 0 and not valid_duration(max_duration):
        return ("DUR", None, 0, 0)
    return (None, category, min_priority, max_duration)


def render_list(store, args):
    error, category, min_priority, max_duration = parse_filter(args)
    if error is not None:
        return ["ERR " + error]
    hits = select(store, category, min_priority, max_duration)
    lines = ["LIST %d" % len(hits)]
    for task in hits:
        lines.append(task.render())
    return lines
