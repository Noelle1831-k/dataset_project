"""Task records, indexed storage and snapshot cloning."""


class Task:
    def __init__(self, tid, title, priority, duration):
        self.tid = tid
        self.title = title
        self.priority = priority
        self.duration = duration
        self.slot = 0
        self.progress = 0

    def clone(self):
        copy = Task(self.tid, self.title, self.priority, self.duration)
        copy.slot = self.slot
        copy.progress = self.progress
        return copy

    def status(self):
        if self.progress >= 100:
            return "done"
        if self.progress >= 70:
            return "progressing"
        if self.progress >= 30:
            return "active"
        return "plan"

    def end(self):
        if self.slot <= 0:
            return 0
        return self.slot + self.duration


class Store:
    def __init__(self):
        self.tasks = {}

    def add(self, task):
        self.tasks[task.tid] = task

    def get(self, tid):
        return self.tasks.get(tid)

    def has(self, tid):
        return tid in self.tasks

    def remove(self, tid):
        del self.tasks[tid]

    def size(self):
        return len(self.tasks)

    def ordered(self):
        return [self.tasks[key] for key in sorted(self.tasks.keys())]

    def free_slot(self, task, start):
        for other in self.tasks.values():
            if other.tid == task.tid or other.slot <= 0:
                continue
            if start < other.end() and other.slot < start + task.duration:
                return start + 1
        return start

    def snapshot(self):
        saved = {}
        for tid, task in self.tasks.items():
            saved[tid] = task.clone()
        return saved

    def restore(self, snapshot):
        self.tasks = snapshot
