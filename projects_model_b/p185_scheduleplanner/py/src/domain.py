"""Immutable schedule entities, bounds, and derived score rules."""

from dataclasses import dataclass, replace
from lexer import ParseIssue, decode_int, valid_name

PRIORITY_MIN, PRIORITY_MAX = 1, 5
EFFORT_MIN, EFFORT_MAX = 1, 600
DEADLINE_MIN, DEADLINE_MAX = 1, 30
URGENT_DEADLINE = 7


@dataclass(frozen=True)
class Task:
    """A scheduled task with immutable update semantics."""
    task_id: str
    priority: int
    effort: int
    deadline: int
    category: str

    @property
    def score(self):
        """Compute the stable urgency/efficiency score."""
        effort_bonus = min(self.effort, 120)
        return self.priority * 1000 + (31 - self.deadline) * 50 + effort_bonus


def check_range(name, value, low, high):
    """Validate one inclusive numeric domain."""
    if value < low or value > high:
        raise ParseIssue("DOMAIN")


def check_name(name, value):
    """Validate an identifier or category token."""
    if not valid_name(value):
        raise ParseIssue("TYPE")
    return value


def make_task(task_id, priority, effort, deadline, category):
    """Build a checked Task from primitive field values."""
    check_name("id", task_id)
    check_name("category", category)
    check_range("priority", priority, PRIORITY_MIN, PRIORITY_MAX)
    check_range("effort", effort, EFFORT_MIN, EFFORT_MAX)
    check_range("deadline", deadline, DEADLINE_MIN, DEADLINE_MAX)
    return Task(task_id, priority, effort, deadline, category)


def task_from_args(args):
    """Decode a complete REGISTER argument map."""
    task_id = args["id"]
    priority = decode_int(args, "priority", True)
    effort = decode_int(args, "effort", True)
    deadline = decode_int(args, "deadline", True)
    category = args["category"]
    return make_task(task_id, priority, effort, deadline, category)


def changed_task(task, args):
    """Apply permitted UPDATE fields while preserving the task id."""
    priority = task.priority
    effort = task.effort
    deadline = task.deadline
    category = task.category
    if "priority" in args:
        priority = decode_int(args, "priority")
    if "effort" in args:
        effort = decode_int(args, "effort")
    if "deadline" in args:
        deadline = decode_int(args, "deadline")
    if "category" in args:
        category = args["category"]
    return make_task(task.task_id, priority, effort, deadline, category)
