"""Schedule entities, constants, and invariant-preserving builders."""

from dataclasses import dataclass

DAY_MINUTES = 1440
MIN_PRIORITY = 1
MAX_PRIORITY = 5
STATUS_OK = 0
STATUS_BAD_ARG = 1
STATUS_NOT_FOUND = 2
STATUS_DUPLICATE = 3


@dataclass
class Task:
    """An immutable indexed schedule task."""

    task_id: int
    name: str
    start: int
    duration: int
    priority: int

    def finish(self):
        """Return the exclusive end minute for this task."""
        return self.start + self.duration

    def score(self):
        """Return the deterministic integer ranking score."""
        return self.priority * 1000 + self.duration * 10 - self.start // 10

    def overlaps(self, other):
        """Return True when the half-open slots intersect."""
        return self.start < other.finish() and other.start < self.finish()

    def clone(self):
        """Return an independent value copy for journal snapshots."""
        return Task(self.task_id, self.name, self.start, self.duration, self.priority)


def make_task(task_id, name, start, duration, priority):
    """Build a task from already validated protocol fields."""
    return Task(int(task_id), str(name), int(start), int(duration), int(priority))


def build_update(previous, start, duration, priority):
    """Retain identity and label while replacing mutable scheduling fields."""
    return Task(previous.task_id, previous.name, int(start), int(duration),
                int(priority))


def priority_label(priority):
    """Map a numeric priority to a stable domain status label."""
    if priority >= 5:
        return "CRITICAL"
    if priority >= 4:
        return "HIGH"
    if priority >= 3:
        return "NORMAL"
    if priority >= 2:
        return "LOW"
    return "MINIMAL"
