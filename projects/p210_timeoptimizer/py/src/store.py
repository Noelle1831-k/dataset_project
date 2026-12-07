"""Core task container with id-ordered iteration and snapshot support."""

MAX_TASKS = 512


class Task:
    def __init__(self, tid, dur, prio, deadline, deps):
        self.tid = tid
        self.dur = dur
        self.prio = prio
        self.deadline = deadline
        self.deps = deps

    def clone(self):
        return Task(self.tid, self.dur, self.prio, self.deadline, list(self.deps))


class Store:
    def __init__(self):
        self.tasks = {}

    def count(self):
        return len(self.tasks)

    def has(self, tid):
        return tid in self.tasks

    def get(self, tid):
        return self.tasks.get(tid)

    def insert(self, task):
        if task.tid in self.tasks:
            return False
        if len(self.tasks) >= MAX_TASKS:
            return False
        self.tasks[task.tid] = task
        return True

    def replace(self, task):
        if task.tid not in self.tasks:
            return False
        self.tasks[task.tid] = task
        return True

    def remove(self, tid):
        """Delete a task and strip the id out of every surviving dependency list."""
        if tid not in self.tasks:
            return False
        del self.tasks[tid]
        for other in self.tasks.values():
            if tid in other.deps:
                trimmed = []
                for dep in other.deps:
                    if dep != tid:
                        trimmed.append(dep)
                other.deps = trimmed
        return True

    def sorted_ids(self):
        return sorted(self.tasks.keys())

    def snapshot(self):
        frame = Store()
        for tid in self.sorted_ids():
            frame.tasks[tid] = self.tasks[tid].clone()
        return frame

    def restore(self, frame):
        self.tasks = frame.snapshot().tasks
