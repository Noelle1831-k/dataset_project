"""Indexed in-memory task repository and aggregate views."""
from domain import restore_task


class Registry:
    def __init__(self):
        self.tasks = {}

    def exists(self, task_id):
        return task_id in self.tasks

    def fetch(self, task_id):
        return self.tasks.get(task_id)

    def insert(self, task):
        self.tasks[task.task_id] = task

    def delete(self, task_id):
        return self.tasks.pop(task_id, None)

    def all_tasks(self):
        return list(self.tasks.values())

    def owner_tasks(self, owner):
        return [task for task in self.tasks.values() if task.owner == owner]

    def owners(self):
        return sorted({task.owner for task in self.tasks.values()})

    def snapshot(self):
        return {task_id: task.record() for task_id, task in self.tasks.items()}

    def restore(self, snapshot):
        self.tasks = {task_id: restore_task(row) for task_id, row in snapshot.items()}

    def count(self):
        return len(self.tasks)
