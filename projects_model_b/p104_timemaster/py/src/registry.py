"""Indexed task repository plus day-level aggregate queries."""


class Registry:
    """Primary key index over Task objects, preserving insertion order."""

    def __init__(self):
        self._tasks = {}
        self._order = []

    def __len__(self):
        return len(self._tasks)

    def has(self, tid):
        return tid in self._tasks

    def get(self, tid):
        """Return the task for an id, or None."""
        return self._tasks.get(tid)

    def insert(self, task):
        self._tasks[task.tid] = task
        self._order.append(task.tid)

    def replace(self, task):
        """Overwrite in place, appending the key when it is new."""
        if task.tid not in self._tasks:
            self._order.append(task.tid)
        self._tasks[task.tid] = task

    def delete(self, tid):
        if tid not in self._tasks:
            return False
        del self._tasks[tid]
        self._order = [key for key in self._order if key != tid]
        return True

    def all_tasks(self):
        return [self._tasks[key] for key in self._order if key in self._tasks]

    def day_tasks(self, day):
        return [task for task in self.all_tasks() if task.day == day]

    def days(self):
        """Distinct days currently holding at least one task."""
        return sorted({task.day for task in self._tasks.values()})

    def state_counts(self):
        counts = {"pending": 0, "done": 0, "skipped": 0}
        for task in self._tasks.values():
            counts[task.state] += 1
        return counts

    def day_load(self, day):
        """Committed minutes on a day, ignoring skipped work."""
        return sum(task.dur for task in self._tasks.values()
                   if task.day == day and task.state != "skipped")
