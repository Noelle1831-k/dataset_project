"""Entity container, indices and schedule state."""

class Task:
    def __init__(self, tid, name, dur, prio, fixed):
        self.tid = tid
        self.name = name
        self.dur = dur
        self.prio = prio
        self.fixed = fixed

    def copy(self):
        return Task(self.tid, self.name, self.dur, self.prio, self.fixed)


class Store:
    def __init__(self):
        self.tasks = {}
        self.order = []
        self.work = 480
        self.brk = 15
        self.applied = 0
        self.limit = 128

    def size(self):
        return len(self.order)

    def get(self, tid):
        if tid in self.tasks:
            return self.tasks[tid]
        return None

    def has(self, tid):
        return tid in self.tasks

    def insert(self, task):
        if task.tid in self.tasks:
            return False
        if len(self.order) >= self.limit:
            return False
        self.tasks[task.tid] = task
        self.order.append(task.tid)
        return True

    def remove(self, tid):
        if tid not in self.tasks:
            return None
        del self.tasks[tid]
        pos = 0
        while pos < len(self.order):
            if self.order[pos] == tid:
                self.order.pop(pos)
                break
            pos += 1
        return tid

    def snapshot(self):
        snap = {"work": self.work, "brk": self.brk, "tasks": {}, "order": []}
        for tid in self.order:
            snap["order"].append(tid)
            snap["tasks"][tid] = self.tasks[tid].copy()
        return snap

    def restore(self, snap):
        self.work = snap["work"]
        self.brk = snap["brk"]
        self.order = list(snap["order"])
        self.tasks = {}
        for tid in snap["order"]:
            self.tasks[tid] = snap["tasks"][tid].copy()

    def ids_sorted(self):
        result = sorted(self.order)
        return result

    def capacity(self):
        return self.work
