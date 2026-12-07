"""Deterministic ranking of tasks by elapsed time."""

from parser import parse_int


def rank_key(task):
    return (-task.elapsed, task.tid)


def top_tasks(store, limit):
    ordered = store.ordered()
    ordered.sort(key=rank_key)
    picked = []
    index = 0
    while index < len(ordered) and index < limit:
        picked.append(ordered[index])
        index += 1
    return picked


def run_rank(store, args):
    if len(args) != 1:
        return (False, "ERR ARGS")
    ok, limit, err = parse_int(args[0], 0, 1000000)
    if not ok:
        return (False, err)
    picked = top_tasks(store, limit)
    lines = []
    position = 1
    for task in picked:
        lines.append("R %d %d %d" % (position, task.tid, task.elapsed))
        position += 1
    lines.append("END %d" % len(picked))
    return (True, "\n".join(lines))
