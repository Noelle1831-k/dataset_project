"""Entity container, lookup index, and state snapshots."""

MAX_TASKS = 200

class Task:
    __slots__ = ("tid", "name", "priority", "duration", "deadline", "status", "start", "finish")

    def __init__(self, tid, name, priority, duration, deadline):
        self.tid = tid
        self.name = name
        self.priority = priority
        self.duration = duration
        self.deadline = deadline
        self.status = 0
        self.start = 0
        self.finish = 0

    def clone(self):
        task = Task(self.tid, self.name, self.priority, self.duration, self.deadline)
        task.status = self.status
        task.start = self.start
        task.finish = self.finish
        return task

class Store:
    def __init__(self):
        self.tasks = []
        self.by_id = {}

    def size(self):
        return len(self.tasks)

    def find(self, tid):
        return self.by_id.get(tid)

    def add(self, task):
        if len(self.tasks) >= MAX_TASKS or task.tid in self.by_id:
            return False
        self.tasks.append(task)
        self.by_id[task.tid] = task
        return True

    def remove(self, tid):
        task = self.by_id.pop(tid, None)
        if task is None:
            return False
        self.tasks.remove(task)
        return True

    def rebuild(self):
        self.by_id = {}
        for task in self.tasks:
            self.by_id[task.tid] = task

    def snapshot(self):
        return [task.clone() for task in self.tasks]

    def restore(self, snapshot):
        self.tasks = [task.clone() for task in snapshot]
        self.rebuild()
