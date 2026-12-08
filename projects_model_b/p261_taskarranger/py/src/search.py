"""Predicate filtering, range scans, and deterministic multi-key ordering."""
from lexer import CliError, parse_int
from domain import parse_category, parse_status


def read_filter(fields):
    """Validate and decode the optional FILTER grammar."""
    parsed = {}
    if "category" in fields:
        parsed["category"] = parse_category(fields["category"])
    if "status" in fields:
        parsed["status"] = parse_status(fields["status"])
    if "minprio" in fields:
        parsed["minprio"] = parse_int(fields["minprio"], 0, 100)
    return parsed


def select_tasks(tasks, category=None, status=None, minprio=None):
    """Apply all supplied predicates and sort by priority, deadline, id."""
    selected = []
    for task in tasks:
        if category is not None and task.category != category:
            continue
        if status is not None and task.status != status:
            continue
        if minprio is not None and task.priority < minprio:
            continue
        selected.append(task)
    selected.sort(key=lambda task: (-task.priority, task.deadline, task.id))
    return selected


def render_task(task):
    """Canonical one-line task projection used by FILTER."""
    return ("TASK id=%d title=%s cat=%s priority=%d duration=%d "
            "deadline=%d status=%s start=%d" %
            (task.id, task.title, task.category, task.priority,
             task.duration, task.deadline, task.status, task.start))


def filter_lines(tasks, fields):
    parsed = read_filter(fields)
    selected = select_tasks(tasks, parsed.get("category"),
                            parsed.get("status"), parsed.get("minprio"))
    lines = ["COUNT %d" % len(selected)]
    for task in selected:
        lines.append(render_task(task))
    return lines
