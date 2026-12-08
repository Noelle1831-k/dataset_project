"""Task entity, status constants, scoring and invariant checks."""
from dataclasses import dataclass

STATUS = {0: "pending", 1: "done"}
PRIORITIES = range(1, 6)


class DomainError(Exception):
    """Domain policy violation with a stable error code."""

    def __init__(self, code):
        super().__init__(code)
        self.code = code


@dataclass
class Task:
    """A scheduled task with a fixed interval and completion flag."""
    task_id: str
    pri: int
    start: int
    dur: int
    done: int = 0

    @property
    def interval(self):
        return (self.start, self.start + self.dur)


def score(task):
    """Return the deterministic integer scheduling score."""
    return (6 - task.pri) * 120 + (1000 - task.start) // 10 + (500 - task.dur) // 5


def status_name(done):
    """Map the stored flag to its protocol token."""
    return STATUS.get(done, "pending")


def overlaps(left, right):
    """Half-open interval intersection test."""
    return left.start < right.start + right.dur and right.start < left.start + left.dur


def build_task(fields):
    """Build a task from already decoded fields."""
    if fields["pri"] not in PRIORITIES:
        raise DomainError("PRI")
    if fields["start"] < 0 or fields["start"] > 1000:
        raise DomainError("START")
    if fields["dur"] < 1 or fields["dur"] > 500:
        raise DomainError("DUR")
    if fields.get("done", 0) not in (0, 1):
        raise DomainError("DONE")
    return Task(fields["id"], fields["pri"], fields["start"], fields["dur"], fields.get("done", 0))
