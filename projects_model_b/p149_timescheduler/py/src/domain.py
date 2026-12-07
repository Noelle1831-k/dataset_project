"""Scheduler entities, immutable task copies, and interval invariants."""

from dataclasses import dataclass, replace
from lexer import CommandError

PRIORITY_MIN = 0
PRIORITY_MAX = 100
DURATION_MIN = 1
DURATION_MAX = 1440
DAY_MINUTES = 1440
STATUSES = ("PENDING", "ACTIVE", "DONE")


@dataclass
class Task:
    """One schedulable task and its optional time block."""

    task_id: str
    title: str
    priority: int
    duration: int
    status: str = "PENDING"
    start: int = -1

    def clone(self):
        """Return an independent value copy for journal snapshots."""
        return replace(self)

    def is_scheduled(self):
        """Tell whether this task owns a time interval."""
        return self.start >= 0

    def end(self):
        """Exclusive end minute of this task's interval."""
        return self.start + self.duration if self.start >= 0 else -1


def make_task(task_id, title, priority, duration):
    """Build a validated task, rejecting any out-of-domain field."""
    if priority < PRIORITY_MIN or priority > PRIORITY_MAX:
        raise CommandError("RANGE")
    if duration < DURATION_MIN or duration > DURATION_MAX:
        raise CommandError("RANGE")
    return Task(task_id, title, priority, duration)


def status_name(value):
    """Normalize a status and keep domain invariants explicit."""
    upper = value.upper()
    if upper not in STATUSES:
        raise CommandError("RANGE")
    return upper


def intervals_overlap(first_start, first_end, second_start, second_end):
    """Half-open interval overlap test with no floating point."""
    return first_start < second_end and second_start < first_end


def task_conflicts(task, other):
    """Check two scheduled tasks for a resource collision."""
    if not task.is_scheduled() or not other.is_scheduled():
        return False
    return intervals_overlap(task.start, task.end(), other.start, other.end())


def task_line(task):
    """Render the canonical inspect/filter task line."""
    start = str(task.start) if task.is_scheduled() else "none"
    return (
        "id=%s title=%s priority=%d duration=%d status=%s start=%s"
        % (task.task_id, task.title, task.priority, task.duration, task.status, start)
    )
