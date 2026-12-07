"""Deterministic multi-key ranking for the TOP command."""

from parser import parse_int

TOP_LIMIT = 999


def rank_key(task):
    return (-task.priority, task.duration, task.task_id)


def rank_tasks(store, k):
    ordered = sorted(store.ordered(), key=rank_key)
    if len(ordered) > k:
        return ordered[:k]
    return ordered


def parse_top_k(args):
    if len(args) != 1:
        return (None, "ARGS")
    limit = parse_int(args[0])
    if limit is None or limit < 1 or limit > TOP_LIMIT:
        return (None, "K")
    return (limit, None)


def render_top(store, args):
    limit, error = parse_top_k(args)
    if error is not None:
        return ["ERR " + error]
    hits = rank_tasks(store, limit)
    lines = ["TOP %d" % len(hits)]
    for task in hits:
        lines.append(task.render())
    return lines
