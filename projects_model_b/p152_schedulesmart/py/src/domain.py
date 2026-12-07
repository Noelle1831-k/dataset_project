"""Task entity, identifier invariants, cloning, and canonical rendering."""

from dataclasses import dataclass, replace

MIN_DURATION = 1
MAX_DURATION = 100000
MIN_PRIORITY = 0
MAX_PRIORITY = 100
MAX_DEADLINE = 1000000
MAX_ID_LEN = 16
MAX_NAME_LEN = 32


class DomainError(ValueError):
    """Raised when an entity violates a domain invariant."""


@dataclass
class Task:
    task_id: str
    name: str
    duration: int
    priority: int
    deadline: int


def _identifier_ok(text):
    if not 1 <= len(text) <= MAX_ID_LEN:
        return False
    for char in text:
        if not (char.isalnum() or char in "_-"):
            return False
    return True


def _name_ok(text):
    if not 1 <= len(text) <= MAX_NAME_LEN:
        return False
    for char in text:
        if not (char.isalnum() or char in "_-.:+"):
            return False
    return True


def make_task(task_id, name, duration, priority, deadline):
    """Build a task or raise DomainError."""
    if not _identifier_ok(task_id) or not _name_ok(name):
        raise DomainError("BAD_ARG")
    if not MIN_DURATION <= duration <= MAX_DURATION:
        raise DomainError("BAD_ARG")
    if not MIN_PRIORITY <= priority <= MAX_PRIORITY:
        raise DomainError("BAD_ARG")
    if not 0 <= deadline <= MAX_DEADLINE:
        raise DomainError("BAD_ARG")
    return Task(task_id, name, duration, priority, deadline)


def updated_task(task, args):
    """Apply already-typed fields to a task using a fresh value object."""
    name = args.get("name", task.name)
    duration = args.get("duration", task.duration)
    priority = args.get("priority", task.priority)
    deadline = args.get("deadline", task.deadline)
    return make_task(task.task_id, name, duration, priority, deadline)


def clone_tasks(tasks):
    """Deep-copy the mutable task records into new value objects."""
    result = []
    for task in tasks:
        result.append(replace(task))
    return result


def render_task(task):
    """Canonical key order shared by inspect and filter output."""
    return "id=%s name=%s duration=%d priority=%d deadline=%d" % (
        task.task_id, task.name, task.duration, task.priority, task.deadline)
