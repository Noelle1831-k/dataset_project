"""Predicate filtering, deterministic multi-key sorting, and top-K output."""

from domain import ACTIVE, DONE, PENDING
from lexer import decode_int, require_keys

STATUSES = {PENDING, ACTIVE, DONE}
SORTS = {"id", "deadline", "priority", "score"}


def _sort_key(task, mode):
    """Build an ascending key whose numeric components carry descending intent."""
    if mode == "id":
        return (task.tid,)
    if mode == "deadline":
        return (task.effective_deadline(), -task.priority, -task.score, task.tid)
    if mode == "priority":
        return (-task.priority, -task.score, task.effective_deadline(), task.tid)
    return (-task.score, -task.priority, task.effective_deadline(), task.tid)


def filter_tasks(registry, args):
    """Select tasks by lifecycle and priority, then sort and truncate."""
    require_keys(args, {"status", "min_priority", "sort", "top"})
    status = args.get("status")
    if status is not None and status not in STATUSES:
        raise ValueError("ARG")
    minimum = decode_int(args.get("min_priority", "0"))
    mode = args.get("sort", "score")
    top = decode_int(args.get("top", "5"))
    if not 0 <= minimum <= 9 or mode not in SORTS or not 1 <= top <= 1000:
        raise ValueError("ARG")
    matches = [task for task in registry.by_status(status)
               if task.priority >= minimum]
    matches.sort(key=lambda task: _sort_key(task, mode))
    shown = matches[:top]
    lines = ["OK FILTER count=%d shown=%d" % (len(matches), len(shown))]
    for task in shown:
        lines.append(
            "TASK id=%s name=%s status=%s priority=%d duration=%d "
            "progress=%d deadline=%d score=%d" % (
                task.tid, task.name, task.status, task.priority,
                task.duration, task.progress, task.deadline, task.score))
    return lines
