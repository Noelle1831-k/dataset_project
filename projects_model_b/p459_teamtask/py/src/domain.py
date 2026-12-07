"""TeamTask entities, status constants and domain invariants."""
from dataclasses import dataclass

STATUSES = ("TODO", "DOING", "REVIEW", "DONE")
TRANSITIONS = {
    "TODO": ("DOING",),
    "DOING": ("TODO", "REVIEW"),
    "REVIEW": ("DOING", "DONE"),
    "DONE": ("REVIEW",),
}
UPDATE_FIELDS = ("owner", "priority", "points", "due", "status")


@dataclass
class Task:
    task_id: str
    owner: str
    priority: int
    points: int
    due: int
    status: str

    def record(self):
        return {
            "id": self.task_id,
            "owner": self.owner,
            "priority": self.priority,
            "points": self.points,
            "due": self.due,
            "status": self.status,
        }

    def render(self):
        return "TASK %s %s %d %d %d %s" % (
            self.task_id, self.owner, self.priority, self.points, self.due, self.status
        )


def build_task(task_id, owner, priority, points, due):
    """Construct a task after all scalar arguments have been validated."""
    return Task(task_id, owner, priority, points, due, "TODO")


def restore_task(record):
    return Task(
        record["id"], record["owner"], record["priority"],
        record["points"], record["due"], record["status"]
    )


def valid_status(status):
    return status in STATUSES


def valid_transition(current, target):
    return target in TRANSITIONS[current] and target != current
