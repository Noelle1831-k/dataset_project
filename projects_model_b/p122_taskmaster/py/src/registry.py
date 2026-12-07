"""Indexed task repository with compact state serialization."""

from domain import MAX_TASKS, decode_task
from lexer import LexError


class Repository:
    """Primary id map plus aggregate counters for TaskMaster."""

    def __init__(self):
        self.tasks = {}
        self.next_id = 1

    def size(self):
        return len(self.tasks)

    def insert(self, task):
        """Insert one task, rejecting duplicate ids or capacity overflow."""
        if task.task_id in self.tasks or len(self.tasks) >= MAX_TASKS:
            raise LexError("LIMIT")
        self.tasks[task.task_id] = task

    def get(self, task_id):
        """Look up a task or raise the stable NOT_FOUND code."""
        task = self.tasks.get(task_id)
        if task is None:
            raise LexError("NOT_FOUND")
        return task

    def remove(self, task_id):
        """Delete a task after a checked lookup."""
        self.get(task_id)
        del self.tasks[task_id]

    def counts(self):
        """Return total, pending, done, and aggregate duration."""
        total = 0
        done = 0
        duration = 0
        for task in self.tasks.values():
            total += 1
            duration += task.duration
            if task.status == "done":
                done += 1
        return total, total - done, done, duration

    def encode_state(self):
        """Serialize the repository, including its next id cursor."""
        records = [task.encode() for task in self.tasks.values()]
        return "\n".join([str(self.next_id)] + records)

    def restore_state(self, blob):
        """Replace all index contents from a journal snapshot."""
        lines = blob.splitlines()
        self.tasks = {}
        self.next_id = int(lines[0]) if lines else 1
        for record in lines[1:]:
            fields = record.split("|")
            task = decode_task(fields)
            self.tasks[task.task_id] = task
