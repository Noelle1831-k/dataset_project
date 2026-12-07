"""Task entities, derived status, and the bounded planner store."""

MAX_TASKS = 128
OPEN = "OPEN"
DONE = "DONE"
OVERDUE = "OVERDUE"


class Task:
    __slots__ = ("tid", "deadline", "priority", "effort", "progress", "done_day")

    def __init__(self, tid, deadline, priority, effort, progress=0, done_day=-1):
        self.tid = tid
        self.deadline = deadline
        self.priority = priority
        self.effort = effort
        self.progress = progress
        self.done_day = done_day

    def clone(self):
        return Task(self.tid, self.deadline, self.priority, self.effort,
                    self.progress, self.done_day)

    def status(self, today):
        if self.done_day >= 0:
            return DONE
        if self.deadline < today:
            return OVERDUE
        return OPEN


class Store:
    def __init__(self):
        self.today = 0
        self.tasks = {}

    def reset(self, today):
        self.today = today
        self.tasks = {}

    def count(self):
        return len(self.tasks)

    def get(self, tid):
        return self.tasks.get(tid)

    def insert(self, task):
        if len(self.tasks) >= MAX_TASKS:
            return False
        self.tasks[task.tid] = task
        return True

    def remove(self, tid):
        if tid not in self.tasks:
            return False
        del self.tasks[tid]
        return True

    def ordered(self):
        return sorted(self.tasks.values(), key=lambda task: task.tid)

    def snapshot(self):
        return (self.today, {tid: task.clone() for tid, task in self.tasks.items()})

    def restore(self, snap):
        self.today = snap[0]
        self.tasks = {tid: task.clone() for tid, task in snap[1].items()}
