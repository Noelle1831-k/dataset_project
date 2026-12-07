"""Predicate filtering and deterministic greedy day scheduling."""

from domain import PENDING, STATUSES
from lexer import LexError, clean_word, parse_uint, require_keys


def filter_tasks(repo, args):
    """Filter indexed tasks and order by priority, requested slot, then id."""
    require_keys(args, {"status", "pri", "tag", "min_dur", "max_dur"})
    status = args.get("status", "").lower()
    if status and status not in STATUSES:
        raise LexError("ARG")
    pri = parse_uint(args["pri"], 1, 5) if "pri" in args else None
    tag = clean_word(args["tag"], "tag", 16) if "tag" in args else None
    low = parse_uint(args["min_dur"], 1, 1440) if "min_dur" in args else 1
    high = parse_uint(args["max_dur"], 1, 1440) if "max_dur" in args else 1440
    if low > high:
        raise LexError("ARG")
    selected = []
    for task in repo.tasks.values():
        if status and task.status != status:
            continue
        if pri is not None and task.pri != pri:
            continue
        if tag is not None and task.tag != tag:
            continue
        if task.duration < low or task.duration > high:
            continue
        selected.append(task)
    selected.sort(key=lambda task: (-task.pri, task.slot, task.task_id))
    total = sum(task.duration for task in selected)
    lines = [f"FILTER count={len(selected)} total={total}"]
    lines.extend(task.line() for task in selected)
    return "\n".join(lines)


def _earliest_fit(occupied, duration):
    cursor = 0
    for start, end in occupied:
        if start - cursor >= duration:
            return cursor
        if end > cursor:
            cursor = end
    if 1440 - cursor >= duration:
        return cursor
    return None


def schedule(repo, args):
    """Pack pending tasks greedily and report the resulting compact plan."""
    require_keys(args, set())
    pending = [task for task in repo.tasks.values() if task.status == PENDING]
    pending.sort(key=lambda task: (-task.pri, task.duration, task.slot, task.task_id))
    occupied = []
    plan = []
    unplaced = 0
    for task in pending:
        start = _earliest_fit(occupied, task.duration)
        if start is None:
            unplaced += 1
            continue
        end = start + task.duration
        occupied.append((start, end))
        occupied.sort()
        plan.append((start, end, task))
    plan.sort(key=lambda row: (row[0], row[2].task_id))
    makespan = max((row[1] for row in plan), default=0)
    lines = [f"PLAN placed={len(plan)} unplaced={unplaced} makespan={makespan}"]
    lines.extend(
        f"SLOT start={start} end={end} id={task.task_id} pri={task.pri}"
        for start, end, task in plan
    )
    return "\n".join(lines)
