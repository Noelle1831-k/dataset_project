"""Indexed task repository with revision tracking and conflict lookup."""
from domain import PLANNED, STATUSES, Task, overlaps


class Registry:
    """Mutable task store; every successful mutation advances the revision."""

    def __init__(self):
        self.tasks = {}
        self.revision = 0

    def get(self, task_id):
        return self.tasks.get(task_id)

    def count(self):
        return len(self.tasks)

    def all_tasks(self):
        return [self.tasks[key].clone() for key in sorted(self.tasks)]

    def register(self, task):
        self.tasks[task.id] = task.clone()
        self.revision += 1

    def replace(self, task):
        self.tasks[task.id] = task.clone()
        self.revision += 1

    def delete(self, task_id):
        del self.tasks[task_id]
        self.revision += 1

    def snapshot(self):
        return ({key: task.clone() for key, task in self.tasks.items()},
                self.revision)

    def restore(self, state):
        tasks, revision = state
        self.tasks = {key: task.clone() for key, task in tasks.items()}
        self.revision = revision

    def find_conflict(self, candidate, exclude_id=None):
        """Find the earliest overlapping PLANNED task deterministically."""
        ordered = sorted(self.tasks.values(), key=lambda task: (task.start,
                                                                task.id))
        for task in ordered:
            if task.id == exclude_id or task.id == candidate.id:
                continue
            if overlaps(candidate, task):
                return task
        return None

    def status_counts(self):
        counts = {status: 0 for status in STATUSES}
        for task in self.tasks.values():
            counts[task.status] += 1
        return counts

    def planned_count(self):
        return sum(1 for task in self.tasks.values()
                   if task.status == PLANNED)
