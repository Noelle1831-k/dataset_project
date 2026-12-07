"""Domain entities, status taxonomy and invariant checks for tasks."""

from dataclasses import dataclass

STATUS_PENDING = "pending"
STATUS_ACTIVE = "active"
STATUS_DONE = "done"
STATUSES = (STATUS_PENDING, STATUS_ACTIVE, STATUS_DONE)

DUR_MIN, DUR_MAX = 1, 600
PRI_MIN, PRI_MAX = 0, 100
START_MIN, START_MAX = 0, 10080
PROG_MIN, PROG_MAX = 0, 100
TITLE_LIMIT = 24
TAG_LIMIT = 16


class DomainError(Exception):
    """Raised when an entity would violate a domain invariant."""

    def __init__(self, code):
        super().__init__(code)
        self.code = code


@dataclass
class Task:
    """A single schedulable unit of work."""

    tid: str
    title: str
    dur: int
    pri: int
    start: int
    progress: int = 0
    tag: str = "general"

    def status(self):
        """Derive the workflow status from the completion percentage."""
        if self.progress >= PROG_MAX:
            return STATUS_DONE
        if self.progress > 0:
            return STATUS_ACTIVE
        return STATUS_PENDING


def build_task(tid, title, dur, pri, start, tag="general"):
    """Construct a task and enforce every field invariant at once."""
    if dur < DUR_MIN or dur > DUR_MAX:
        raise DomainError("BAD_ARG")
    if pri < PRI_MIN or pri > PRI_MAX:
        raise DomainError("BAD_ARG")
    if start < START_MIN or start > START_MAX:
        raise DomainError("BAD_ARG")
    return Task(tid=tid, title=title, dur=dur, pri=pri, start=start, tag=tag)


def apply_progress(task, progress):
    """Validate and store a new completion percentage."""
    if progress < PROG_MIN or progress > PROG_MAX:
        raise DomainError("BAD_ARG")
    task.progress = progress
    return task


def clone_task(task):
    """Copy a task so journal snapshots stay independent of live edits."""
    return Task(
        tid=task.tid,
        title=task.title,
        dur=task.dur,
        pri=task.pri,
        start=task.start,
        progress=task.progress,
        tag=task.tag,
    )


def rank_key(task):
    """Total order used by planning and by filtered row rendering."""
    return (-task.pri, task.dur, task.tid)
