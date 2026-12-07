"""Scheduler entities, derived status, and invariant-preserving task builders."""

from dataclasses import dataclass, replace

PENDING = "PENDING"
ACTIVE = "ACTIVE"
DONE = "DONE"
MIN_PRIORITY = 1
MAX_PRIORITY = 5
MIN_EFFORT = 15
MAX_EFFORT = 480
MIN_DUE = 1
MAX_DUE = 365


@dataclass
class Task:
    id: str
    owner: str
    priority: int
    effort: int
    due: int
    progress: int = 0

    @property
    def status(self):
        """Derive status solely from progress."""
        return status_for(self.progress)

    def copy(self):
        """Return an independent entity copy for journal snapshots."""
        return Task(self.id, self.owner, self.priority, self.effort, self.due, self.progress)

    def as_state(self):
        """Serialize to a plain dictionary for repository snapshots."""
        return {
            "id": self.id,
            "owner": self.owner,
            "priority": self.priority,
            "effort": self.effort,
            "due": self.due,
            "progress": self.progress,
        }

    @classmethod
    def from_state(cls, state):
        """Rebuild a task from a journal snapshot dictionary."""
        return cls(state["id"], state["owner"], state["priority"],
                   state["effort"], state["due"], state["progress"])


def status_for(progress):
    """Map an integer progress percentage to a canonical status."""
    if progress == 0:
        return PENDING
    if progress >= 100:
        return DONE
    return ACTIVE


def make_task(task_id, owner, priority, effort, due):
    """Build a validated pending task."""
    task = Task(task_id, owner, priority, effort, due, 0)
    if not invariants_hold(task):
        raise ValueError("invalid task")
    return task


def invariants_hold(task):
    """Check all scalar bounds without side effects."""
    if not task.id or len(task.id) > 16 or not task.owner or len(task.owner) > 12:
        return False
    if task.priority < MIN_PRIORITY or task.priority > MAX_PRIORITY:
        return False
    if task.effort < MIN_EFFORT or task.effort > MAX_EFFORT:
        return False
    if task.due < MIN_DUE or task.due > MAX_DUE:
        return False
    return 0 <= task.progress <= 100


def update_fields(task, changes):
    """Apply already validated field changes and return a fresh task."""
    priority = changes.get("priority", task.priority)
    effort = changes.get("effort", task.effort)
    due = changes.get("due", task.due)
    progress = changes.get("progress", task.progress)
    candidate = replace(task, priority=priority, effort=effort, due=due, progress=progress)
    if not invariants_hold(candidate):
        raise ValueError("invalid task update")
    return candidate


def valid_changes(changes):
    """Accept a non-empty subset of the four mutable scalar fields."""
    if not changes:
        return False
    for key in changes:
        if key not in ("priority", "effort", "due", "progress"):
            return False
    return True
