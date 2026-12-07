"""TimeSync entities, status constants and invariant checks."""

from dataclasses import dataclass

STATUS_OPEN = 0
STATUS_DONE = 1
STATUS_NAMES = {STATUS_OPEN: "OPEN", STATUS_DONE: "DONE"}
DAY_MINUTES = 1440
MIN_PRIORITY = 1
MAX_PRIORITY = 5
MIN_DURATION = 1
MAX_DURATION = 240


@dataclass
class Task:
    id: str
    title: str
    priority: int
    duration: int
    start: int
    status: int
    progress: int

    @property
    def end(self):
        """Return the exclusive end minute of the task slot."""
        return self.start + self.duration


def valid_slot(duration, start):
    """Check both range and same-day slot invariants."""
    return (MIN_DURATION <= duration <= MAX_DURATION
            and 0 <= start < DAY_MINUTES
            and start + duration <= DAY_MINUTES)


def make_task(task_id, title, priority, duration, start):
    """Build a fresh OPEN task, returning None when any invariant fails."""
    if not (MIN_PRIORITY <= priority <= MAX_PRIORITY):
        return None
    if not valid_slot(duration, start):
        return None
    return Task(task_id, title, priority, duration, start, STATUS_OPEN, 0)


def clone_task(task):
    """Create an independent copy for snapshot journaling."""
    return Task(task.id, task.title, task.priority, task.duration,
                task.start, task.status, task.progress)


def score_of(task):
    """Compute the exact non-negative productivity score."""
    base = task.progress * (6 - task.priority)
    return base + (50 if task.status == STATUS_DONE else 0)


def status_name(status):
    """Map an internal status constant to its protocol token."""
    return STATUS_NAMES.get(status, "OPEN")


def parse_status(text):
    """Decode OPEN/DONE (case-insensitive) or return None."""
    upper = text.upper()
    if upper == "OPEN":
        return STATUS_OPEN
    if upper == "DONE":
        return STATUS_DONE
    return None
