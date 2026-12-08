"""Task entity, lifecycle constants, and invariant-preserving transitions."""
from dataclasses import dataclass

OPEN = "OPEN"
ACTIVE = "ACTIVE"
DONE = "DONE"
STATUSES = (OPEN, ACTIVE, DONE)
MAX_BPS = 10000


def status_for(spent: int, estimate: int) -> str:
    """Derive lifecycle state from actual and planned minutes."""
    if spent <= 0:
        return OPEN
    if spent >= estimate:
        return DONE
    return ACTIVE


def progress_for(spent: int, estimate: int) -> int:
    """Return completion in basis points with capped integer division."""
    if estimate <= 0:
        return 0
    return min(MAX_BPS, spent * MAX_BPS // estimate)


@dataclass
class Task:
    """A mutable scheduled unit with a stable identity."""
    task_id: str
    title: str
    priority: int
    estimate: int
    spent: int = 0

    def status(self) -> str:
        """Expose the current derived status."""
        return status_for(self.spent, self.estimate)

    def progress_bps(self) -> int:
        """Expose progress as a fixed-point integer."""
        return progress_for(self.spent, self.estimate)

    def remaining(self) -> int:
        """Minutes still planned, never negative."""
        return max(0, self.estimate - self.spent)

    def add_work(self, minutes: int) -> None:
        """Accumulate actual minutes exactly."""
        self.spent += minutes

    def replan(self, priority: int, estimate: int) -> None:
        """Replace planning fields while preserving recorded work."""
        self.priority = priority
        self.estimate = estimate

    def snapshot(self) -> dict:
        """Return a detached serializable representation."""
        return {
            "task_id": self.task_id, "title": self.title, "priority": self.priority,
            "estimate": self.estimate, "spent": self.spent,
        }

    @classmethod
    def restore(cls, data: dict) -> "Task":
        """Rebuild an entity from a journal snapshot."""
        return cls(data["task_id"], data["title"], data["priority"],
                   data["estimate"], data["spent"])
