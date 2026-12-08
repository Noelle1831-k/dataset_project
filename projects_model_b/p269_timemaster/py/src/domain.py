"""Task entities, lifecycle constants, and integer scoring invariants."""

from dataclasses import dataclass

PENDING = "pending"
ACTIVE = "active"
DONE = "done"
NO_DEADLINE = 10001


@dataclass
class Task:
    """One unit of planned work in the managed day."""

    tid: str
    name: str
    duration: int
    priority: int
    deadline: int
    progress: int = 0
    seq: int = 0

    @property
    def status(self):
        """Derive lifecycle status from effort, never storing stale flags."""
        if self.progress >= self.duration:
            return DONE
        if self.progress > 0:
            return ACTIVE
        return PENDING

    @property
    def score(self):
        """Return the exact non-negative productivity score."""
        ratio_bp = min(self.progress, self.duration) * 10000 // self.duration
        return self.priority * 1000 + ratio_bp // 10

    def effective_deadline(self):
        """Map the optional deadline sentinel for stable ascending sorts."""
        return NO_DEADLINE if self.deadline == 0 else self.deadline

    def copy(self):
        """Return an independent record suitable for journal restoration."""
        return Task(self.tid, self.name, self.duration, self.priority,
                    self.deadline, self.progress, self.seq)


def id_is_valid(value):
    """Ids start with a letter and use letters, digits, underscore, or dash."""
    if not 1 <= len(value) <= 16 or not value[0].isalpha():
        return False
    return all(ch.isalnum() or ch in "_-" for ch in value)


def name_is_valid(value):
    """Names are compact printable protocol tokens."""
    return 1 <= len(value) <= 24 and all(33 <= ord(ch) <= 126 for ch in value)


def make_task(tid, name, duration, priority, deadline, seq):
    """Build a task after checking type-independent field invariants."""
    if not id_is_valid(tid) or not name_is_valid(name):
        raise ValueError("ARG")
    if not 1 <= duration <= 600 or not 1 <= priority <= 9:
        raise ValueError("ARG")
    if not 0 <= deadline <= 10000:
        raise ValueError("ARG")
    return Task(tid, name, duration, priority, deadline, 0, seq)
