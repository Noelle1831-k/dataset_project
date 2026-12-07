"""Task containers, id indexing and deep state snapshots."""

MAX_ALARMS = 8
HISTORY_DEPTH = 64


class Task:
    def __init__(self, tid, name, budget):
        self.tid = tid
        self.name = name
        self.budget = budget
        self.elapsed = 0
        self.since = -1
        self.alarms = []


def usage_bps(task):
    if task.budget == 0:
        return 0 if task.elapsed == 0 else 10000
    scaled = task.elapsed * 10000 // task.budget
    return scaled if scaled < 10000 else 10000


class Store:
    def __init__(self):
        self.tasks = {}

    def add(self, task):
        self.tasks[task.tid] = task
        return task

    def get(self, tid):
        return self.tasks.get(tid)

    def remove(self, tid):
        self.tasks.pop(tid)

    def ids(self):
        return sorted(self.tasks)

    def ordered(self):
        result = []
        for tid in self.ids():
            result.append(self.tasks[tid])
        return result

    def size(self):
        return len(self.tasks)

    def snapshot(self):
        clone = Store()
        for tid in self.ids():
            item = self.tasks[tid]
            copy = Task(item.tid, item.name, item.budget)
            copy.elapsed = item.elapsed
            copy.since = item.since
            copy.alarms = list(item.alarms)
            clone.tasks[tid] = copy
        return clone
