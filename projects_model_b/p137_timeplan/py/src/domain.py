"""Task entity, derived status rules and scheduling invariants."""
from dataclasses import dataclass
from lexer import decode_int, valid_name, MAX_ID_LEN, MAX_TITLE_LEN

DAY_MINUTES = 1440
MAX_DAY = 3650
MAX_MINUTES = 3660 * DAY_MINUTES
STATUS_OPEN = "open"
STATUS_PLANNED = "planned"
STATUS_DONE = "done"
STATUSES = (STATUS_OPEN, STATUS_PLANNED, STATUS_DONE)


@dataclass
class Task:
    """A mutable schedule record whose status is always derived."""
    id: str
    title: str
    priority: int
    est: int
    deadline: int
    spent: int = 0
    start: int = 0
    length: int = 0

    def status(self):
        """Derive status from progress first, then slot presence."""
        if self.spent >= self.est:
            return STATUS_DONE
        if self.length > 0:
            return STATUS_PLANNED
        return STATUS_OPEN

    def remaining(self):
        """Minutes still needed before the estimate is met."""
        return self.est - self.spent

    def clone(self):
        """Return a detached copy used by journal snapshots."""
        return Task(self.id, self.title, self.priority, self.est, self.deadline,
                    self.spent, self.start, self.length)


def build_task(fields):
    """Validate base registration fields and build a task, or return None."""
    task_id = fields.get("id")
    title = fields.get("title")
    if not valid_name(task_id, MAX_ID_LEN) or not valid_name(title, MAX_TITLE_LEN):
        return None
    priority = decode_int(fields.get("priority"), 1, 5)
    est = decode_int(fields.get("est"), 1, 1440)
    deadline = decode_int(fields.get("deadline"), 0, MAX_DAY)
    if priority is None or est is None or deadline is None:
        return None
    return Task(task_id, title, priority, est, deadline)


def deadline_limit(task):
    """Exclusive minute bound covering the whole deadline day."""
    return (task.deadline + 1) * DAY_MINUTES


def slots_overlap(first, second):
    """Half-open interval overlap test."""
    return first.start < second.start + second.length and second.start < first.start + first.length
