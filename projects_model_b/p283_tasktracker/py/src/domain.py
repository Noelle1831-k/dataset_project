"""Domain entities and schedule invariants."""
from dataclasses import dataclass

MIN_PRIORITY = 1
MAX_PRIORITY = 5
MIN_DURATION = 1
MAX_DURATION = 480
MIN_START = 0
MAX_MINUTE = 1440
MIN_PROGRESS = 0
MAX_PROGRESS = 100

STATUS_PENDING = "PENDING"
STATUS_ACTIVE = "ACTIVE"
STATUS_DONE = "DONE"


@dataclass
class Task:
    """A registered task and its mutable scheduling fields."""
    id: str
    title: str
    priority: int
    duration: int
    start: int
    progress: int


def valid_atom(text, limit):
    """Validate the compact identifier/title alphabet."""
    if len(text) < 1 or len(text) > limit:
        return False
    for ch in text:
        if not (ch.isalnum() or ch == "_" or ch == "-"):
            return False
    return True


def task_end(task):
    """Exclusive end minute for a task."""
    return task.start + task.duration


def task_status(task):
    """Derive the status from progress."""
    if task.progress == 0:
        return STATUS_PENDING
    if task.progress >= 100:
        return STATUS_DONE
    return STATUS_ACTIVE


def task_score(task):
    """Compute the deterministic ranking score."""
    return task.priority * 10000 + task.progress * 100 + (MAX_MINUTE - task_end(task))


def overlaps(left, right):
    """Half-open interval intersection test."""
    return left.start < task_end(right) and right.start < task_end(left)


def clone_task(task):
    """Copy a task so journal snapshots remain isolated."""
    return Task(task.id, task.title, task.priority, task.duration,
                task.start, task.progress)


def build_task(ident, title, priority, duration, start):
    """Build a pending task after checking static invariants."""
    if not valid_atom(ident, 16) or not valid_atom(title, 24):
        return None
    task = Task(ident, title, priority, duration, start, 0)
    if task_end(task) > MAX_MINUTE:
        return None
    return task


def validate_task(task):
    """Validate mutable fields and derived interval bounds."""
    if task.priority < MIN_PRIORITY or task.priority > MAX_PRIORITY:
        return "RANGE"
    if task.duration < MIN_DURATION or task.duration > MAX_DURATION:
        return "RANGE"
    if task.start < MIN_START or task.start > MAX_MINUTE:
        return "RANGE"
    if task.progress < MIN_PROGRESS or task.progress > MAX_PROGRESS:
        return "RANGE"
    if task_end(task) > MAX_MINUTE:
        return "RANGE"
    return None
