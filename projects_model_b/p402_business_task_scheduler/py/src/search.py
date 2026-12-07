"""Predicate filtering, stable multi-key ordering, and canonical task lines."""

from lexer import parse_owner, parse_status, parse_int, require_keys


def task_line(task):
    """Render one task using the fixed canonical key order."""
    return (f"TASK id={task.id} owner={task.owner} priority={task.priority} "
            f"due={task.due} effort={task.effort} progress={task.progress} status={task.status}")


def filter_tasks(registry, values):
    """Apply optional predicates and return an error and complete output lines."""
    err = require_keys(values, (), ("owner", "status", "min_priority", "due_before"))
    if err:
        return err, []
    owner = values.get("owner")
    status = values.get("status")
    if owner is not None:
        owner = parse_owner(owner)
        if owner is None:
            return "RANGE", []
    if status is not None:
        status = parse_status(status)
        if status is None:
            return "RANGE", []
    min_priority = 1
    due_before = 365
    if "min_priority" in values:
        min_priority = parse_int(values["min_priority"], 1, 5)
        if min_priority is None:
            return "RANGE", []
    if "due_before" in values:
        due_before = parse_int(values["due_before"], 1, 365)
        if due_before is None:
            return "RANGE", []
    matches = []
    for task in registry.all_tasks():
        if owner is not None and task.owner != owner:
            continue
        if status is not None and task.status != status:
            continue
        if task.priority < min_priority:
            continue
        if task.due > due_before:
            continue
        matches.append(task)
    matches.sort(key=lambda task: (-task.priority, task.due, task.id))
    lines = [f"FILTER count={len(matches)}"]
    for task in matches:
        lines.append(task_line(task))
    return "", lines
