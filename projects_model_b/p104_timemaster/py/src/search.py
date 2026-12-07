"""Predicate filters, deterministic ordering and top-K projections."""


def plan_order(tasks):
    """Priority first, then short blocks, then earlier starts, then id."""
    return sorted(tasks, key=lambda task: (-task.pri, task.dur, task.start, task.tid))


def select_for_plan(registry, day, limit):
    """Non-skipped tasks of a day, truncated to the plan limit."""
    eligible = [task for task in registry.day_tasks(day) if task.state != "skipped"]
    return plan_order(eligible)[:limit]


def pack_slots(tasks):
    """Pack tasks back-to-back from the earliest selected start."""
    if not tasks:
        return [], 0, 0, 0
    base = min(task.start for task in tasks)
    cursor = base
    slots = []
    pri_total = 0
    for task in tasks:
        slots.append((task, cursor))
        cursor += task.dur
        pri_total += task.pri
    total = cursor - base
    score = (pri_total * 100) // len(tasks)
    return slots, total, cursor, score


def task_score(task):
    """Productivity points contributed by one task."""
    if task.state == "done":
        return task.pri * 100 + task.dur // 10
    if task.state == "pending":
        return task.pri * 10
    return 0


def leaderboard_rows(registry, limit, day_filter):
    """Per-day score rows sorted by score desc and day asc."""
    rows = []
    for day in registry.days():
        if day_filter is not None and day != day_filter:
            continue
        tasks = registry.day_tasks(day)
        score = sum(task_score(task) for task in tasks)
        done = len([task for task in tasks if task.state == "done"])
        rows.append((day, score, done, len(tasks)))
    rows.sort(key=lambda row: (-row[1], row[0]))
    return rows[:limit]


def render_plan(day, slots, total, finish, score):
    lines = ["OK PLAN day=%d count=%d total=%d finish=%d score=%d"
             % (day, len(slots), total, finish, score)]
    for index, slot in enumerate(slots, 1):
        task, at = slot
        lines.append("SLOT %d %s at=%d dur=%d pri=%d"
                     % (index, task.tid, at, task.dur, task.pri))
    return lines


def render_leaderboard(rows):
    lines = ["OK LEADERBOARD count=%d" % len(rows)]
    for index, row in enumerate(rows, 1):
        day, score, done, total = row
        lines.append("RANK %d day=%d score=%d done=%d total=%d"
                     % (index, day, score, done, total))
    return lines
