"""Indexed in-memory task repository with owner buckets and state snapshots."""

from domain import Task, PENDING, ACTIVE, DONE


class Registry:
    """Owns tasks and maintains a secondary owner index."""

    def __init__(self):
        self.tasks = {}
        self.owners = {}

    def add(self, task):
        """Insert a new task and update its owner bucket."""
        if task.id in self.tasks:
            return False
        self.tasks[task.id] = task
        bucket = self.owners.get(task.owner)
        if bucket is None:
            bucket = set()
            self.owners[task.owner] = bucket
        bucket.add(task.id)
        return True

    def get(self, task_id):
        """Look up a task by identifier."""
        return self.tasks.get(task_id)

    def all_tasks(self):
        """Return every task as a list for scans and sorting."""
        return list(self.tasks.values())

    def owner_ids(self, owner):
        """Return the id set for one owner, or an empty set."""
        return self.owners.get(owner, set())

    def owner_names(self):
        """Return owner names in ascending lexical order."""
        return sorted(self.owners.keys())

    def count_status(self):
        """Aggregate derived status counts for team metrics."""
        counts = {PENDING: 0, ACTIVE: 0, DONE: 0}
        for task in self.tasks.values():
            counts[task.status] += 1
        return counts

    def snapshot(self):
        """Capture a detached dictionary state for the journal."""
        state = {}
        for task_id, task in self.tasks.items():
            state[task_id] = task.as_state()
        return state

    def restore(self, state):
        """Replace all tasks and rebuild indexes from a snapshot."""
        self.tasks = {}
        self.owners = {}
        for task_id in sorted(state.keys()):
            self.add(Task.from_state(state[task_id]))

    def revision(self):
        """Expose a compact repository size counter."""
        return len(self.tasks)
