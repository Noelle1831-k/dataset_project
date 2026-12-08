"""Indexed task repository and aggregate counters."""
from typing import Dict, List
from domain import DONE, OPEN, ACTIVE, Task


class TaskRegistry:
    """Owns the current task set and provides indexed access."""

    def __init__(self) -> None:
        self._tasks: Dict[str, Task] = {}

    def add(self, task: Task) -> bool:
        """Insert a task only when its identity is unused."""
        if task.task_id in self._tasks:
            return False
        self._tasks[task.task_id] = task
        return True

    def get(self, task_id: str):
        """Look up one task, returning None when absent."""
        return self._tasks.get(task_id)

    def remove(self, task_id: str) -> bool:
        """Delete a task and report whether it existed."""
        if task_id not in self._tasks:
            return False
        del self._tasks[task_id]
        return True

    def all_tasks(self) -> List[Task]:
        """Return entities for scanning and reporting."""
        return list(self._tasks.values())

    def counts(self) -> Dict[str, int]:
        """Count lifecycle states in one pass."""
        result = {OPEN: 0, ACTIVE: 0, DONE: 0}
        for task in self._tasks.values():
            result[task.status()] += 1
        return result

    def totals(self):
        """Return aggregate planned and actual minutes."""
        estimate = 0
        spent = 0
        for task in self._tasks.values():
            estimate += task.estimate
            spent += task.spent
        return estimate, spent

    def snapshot(self) -> Dict[str, dict]:
        """Capture a detached state image for rollback."""
        return {key: task.snapshot() for key, task in self._tasks.items()}

    def restore(self, snapshot: Dict[str, dict]) -> None:
        """Replace all tasks from a prior snapshot."""
        self._tasks = {key: Task.restore(data) for key, data in snapshot.items()}
