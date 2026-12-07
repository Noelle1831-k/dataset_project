"""Top-K ranking with explicit multi-key tie-breaking."""

from parser import parse_bounded
from store import DONE


def ranked_tasks(store, limit):
    pending = [t for t in store.tasks.values()
               if t.status(store.today) != DONE]
    pending.sort(key=lambda t: (-t.priority, t.deadline, t.tid))
    return pending[:limit]


def report_top(store, tokens):
    if len(tokens) != 1:
        return ["ERR SYNTAX"]
    limit = parse_bounded(tokens[0], 0, 1000)
    if limit is None:
        return ["ERR RANGE"]
    chosen = ranked_tasks(store, limit)
    lines = ["TOP %d" % len(chosen)]
    for index, task in enumerate(chosen, 1):
        lines.append("RANK %d %d %d %d %d %d %s" % (
            index, task.tid, task.priority, task.deadline, task.effort,
            task.progress, task.status(store.today)))
    return lines
