"""Core task container with an ID-sorted binary-search index."""

from parser import MAX_HISTORY, MAX_TASKS


class Task:
    """One schedulable TimePlan task."""

    def __init__(self, task_id, deadline, duration, priority):
        self.id = task_id
        self.deadline = deadline
        self.duration = duration
        self.priority = priority
        self.progress = 0
        self.done = False

    def status(self):
        return "DONE" if self.done else "OPEN"

    def snapshot(self):
        return (self.id, self.deadline, self.duration, self.priority,
                self.progress, self.done)


class Store:
    """Holds tasks plus the bounded undo action stack."""

    def __init__(self):
        self.tasks = []
        self.actions = []
        self.next_serial = 1

    def find(self, task_id):
        """Binary search the sorted task vector by identifier."""
        low = 0
        high = len(self.tasks) - 1
        while low <= high:
            middle = (low + high) // 2
            current = self.tasks[middle]
            if current.id == task_id:
                return middle
            if current.id < task_id:
                low = middle + 1
            else:
                high = middle - 1
        return -1

    def insert(self, task):
        """Insert a task while preserving ascending ID order."""
        if len(self.tasks) >= MAX_TASKS:
            return False
        position = 0
        while position < len(self.tasks) and self.tasks[position].id < task.id:
            position += 1
        self.tasks.insert(position, task)
        return True

    def erase_at(self, index):
        """Remove a task by validated index."""
        if index < 0 or index >= len(self.tasks):
            return None
        return self.tasks.pop(index)

    def restore(self, task):
        """Restore a snapshot, replacing any current task with the same ID."""
        index = self.find(task.id)
        if index >= 0:
            self.tasks[index] = task
            return True
        return self.insert(task)

    def push_action(self, kind, task):
        """Record an inverse-capable snapshot for the undo stack."""
        if len(self.actions) >= MAX_HISTORY:
            self.actions.pop(0)
        self.actions.append((kind, task.snapshot()))
        self.next_serial += 1

    def pop_action(self):
        """Remove and return the newest action record."""
        if len(self.actions) == 0:
            return None
        return self.actions.pop()

    def reset(self):
        """Clear tasks and history for a fresh engine instance."""
        self.tasks = []
        self.actions = []
        self.next_serial = 1
