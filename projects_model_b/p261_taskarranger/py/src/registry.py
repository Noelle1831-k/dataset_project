"""Indexed task repository and aggregate counters."""


class Repository:
    """Dictionary-backed primary store keyed by positive task id."""

    def __init__(self):
        self.items = {}

    def add(self, task):
        if task.id in self.items:
            return False
        self.items[task.id] = task
        return True

    def get(self, task_id):
        return self.items.get(task_id)

    def remove(self, task_id):
        return self.items.pop(task_id, None)

    def count(self):
        return len(self.items)

    def tasks(self):
        return list(self.items.values())

    def snapshot(self):
        return [self.items[key].clone() for key in sorted(self.items)]

    def restore(self, snapshot):
        self.items = {task.id: task.clone() for task in snapshot}

    def counts(self):
        pending = 0
        planned = 0
        for task in self.items.values():
            if task.status == "PENDING":
                pending += 1
            else:
                planned += 1
        return {"total": len(self.items), "PENDING": pending, "PLANNED": planned}

    def total_duration(self):
        total = 0
        for task in self.items.values():
            total += task.duration
        return total
