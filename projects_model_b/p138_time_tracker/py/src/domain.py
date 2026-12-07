"""Task entity, protocol limits, and small domain invariants."""

from dataclasses import dataclass
from lexer import valid_id, valid_name, valid_category

MAX_TASKS = 512
STATUS_READY = "READY"
STATUS_RUNNING = "RUNNING"
STATUS_ALERT = "ALERT"


@dataclass
class Task:
    id: str
    name: str
    category: str
    budget: int
    alert_at: int
    actual: int = 0
    sessions: int = 0
    running: bool = False
    started: int = -1


def valid_registration(task_id, name, category, budget, alert_at):
    """Check identifiers and the threshold invariant for a new task."""
    if not valid_id(task_id) or not valid_name(name):
        return False
    if not valid_category(category):
        return False
    if budget < 1 or budget > 1_000_000:
        return False
    return 0 <= alert_at <= budget


def new_task(task_id, name, category, budget, alert_at):
    """Build a ready task with no accumulated sessions."""
    return Task(task_id, name, category, budget, alert_at)


def task_to_dict(task):
    """Create a detached snapshot representation of a task."""
    return {
        "id": task.id,
        "name": task.name,
        "category": task.category,
        "budget": task.budget,
        "alert_at": task.alert_at,
        "actual": task.actual,
        "sessions": task.sessions,
        "running": task.running,
        "started": task.started,
    }


def task_from_dict(data):
    """Rebuild a task from a journal snapshot dictionary."""
    return Task(
        data["id"], data["name"], data["category"], data["budget"],
        data["alert_at"], data["actual"], data["sessions"],
        data["running"], data["started"],
    )


def is_alerting(task):
    """A task alarms once its accumulated minutes reach the threshold."""
    return task.actual >= task.alert_at


def status_of(task):
    """Return the externally visible task status."""
    if task.running:
        return STATUS_RUNNING
    if is_alerting(task):
        return STATUS_ALERT
    return STATUS_READY
