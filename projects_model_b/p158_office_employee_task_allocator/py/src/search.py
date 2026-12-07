"""Predicate filtering, multi-key sorting and bounded top-K selection."""

from lexer import check_keys, enum_field, int_field

STATUS_CHOICES = ("OPEN", "ACTIVE", "COMPLETE", "ALL")
SORT_CHOICES = ("TASK", "SKILL", "EFFORT", "PRIORITY", "PROGRESS", "EMP", "NAME")
ORDER_CHOICES = ("ASC", "DESC")


def sort_key(name):
    """Map a sort name to a task projection used by the stable sorts."""
    if name == "SKILL":
        return lambda task: task.skill
    if name == "EFFORT":
        return lambda task: task.effort
    if name == "PRIORITY":
        return lambda task: task.priority
    if name == "PROGRESS":
        return lambda task: task.progress
    if name == "EMP":
        return lambda task: task.owner or "~"
    if name == "NAME":
        return lambda task: task.title
    return lambda task: task.ident


def select(repo, status, sort, order, limit):
    """Filter by status, sort with identifier tie-break, then truncate."""
    rows = []
    for task in repo.tasks.values():
        if status != "ALL" and task.status != status:
            continue
        rows.append(task)
    rows.sort(key=lambda task: task.ident)
    rows.sort(key=sort_key(sort), reverse=(order == "DESC"))
    return rows[:limit]


def render_row(task):
    """Canonical single-line rendering for one filtered task."""
    owner = task.owner or "-"
    return "ROW task=%s emp=%s status=%s progress=%d skill=%d effort=%d priority=%d" % (
        task.ident,
        owner,
        task.status,
        task.progress,
        task.skill,
        task.effort,
        task.priority,
    )


def filter_tasks(fields, repo):
    """Decode FILTER arguments and return row lines plus the count footer."""
    check_keys(fields, {"status", "sort", "order", "limit"})
    status = enum_field(fields, "status", STATUS_CHOICES, "ALL")
    sort = enum_field(fields, "sort", SORT_CHOICES, "TASK")
    order = enum_field(fields, "order", ORDER_CHOICES, "ASC")
    limit = int_field(fields, "limit", 0, 200, 200)
    rows = select(repo, status, sort, order, limit)
    lines = [render_row(task) for task in rows]
    lines.append("FILTER count=%d" % len(rows))
    return lines
