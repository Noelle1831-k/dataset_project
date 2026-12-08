"""Indexed repository for tasks, habits and reserved schedule slots."""
from domain import Habit, Slot, Task


class Registry:
    def __init__(self):
        self.tasks = {}
        self.habits = {}
        self.slots = []

    def add_task(self, task):
        """Insert a task under its unique identifier."""
        self.tasks[task.id] = task

    def get_task(self, task_id):
        """Look up a task or return None."""
        return self.tasks.get(task_id)

    def remove_task(self, task_id):
        """Delete a task and every reservation owned by it."""
        if task_id in self.tasks:
            del self.tasks[task_id]
            self.slots = [s for s in self.slots if s.task_id != task_id]

    def overlap(self, start, end):
        """Return the first existing slot that intersects [start, end)."""
        for slot in self.slots:
            if start < slot.end() and slot.start < end:
                return slot
        return None

    def add_slot(self, task_id, start, minutes):
        """Append one validated reservation."""
        self.slots.append(Slot(task_id, start, minutes))

    def habit(self, habit_id):
        """Find a habit, if present."""
        return self.habits.get(habit_id)

    def task_count(self):
        """Number of indexed tasks."""
        return len(self.tasks)
