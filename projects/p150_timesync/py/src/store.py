"""Task container, lookups and half-open interval overlap checks."""

SLOT_MIN = 5
DAY_MIN = 1440
MAX_TITLE = 64
MAX_TASKS = 120


class Task:
    def __init__(self, tid, title, prio, start, dur):
        self.tid = tid
        self.title = title
        self.prio = prio
        self.start = start
        self.dur = dur

    def end(self):
        return self.start + self.dur

    def clone(self):
        return Task(self.tid, self.title, self.prio, self.start, self.dur)


class Store:
    def __init__(self):
        self.tasks = {}
        self.changes = 0

    def clear(self):
        self.tasks = {}
        self.changes = 0

    def count(self):
        return len(self.tasks)

    def get(self, tid):
        return self.tasks.get(tid)

    def exists(self, tid):
        return tid in self.tasks

    def insert(self, task):
        self.tasks[task.tid] = task
        self.changes += 1

    def remove(self, tid):
        task = self.tasks.get(tid)
        if task is None:
            return None
        del self.tasks[tid]
        self.changes += 1
        return task

    def values(self):
        rows = []
        for task in self.tasks.values():
            rows.append(task)
        return rows

    def overlaps(self, start, dur, ignore_id):
        end = start + dur
        for task in self.tasks.values():
            if task.tid == ignore_id:
                continue
            if start < task.end() and task.start < end:
                return True
        return False

    def free_minutes(self):
        used = 0
        for task in self.tasks.values():
            used += task.dur
        return DAY_MIN - used
