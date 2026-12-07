"""In-memory task container with id index and deterministic ordering."""

CAPACITY = 1024


def status_of(task):
    if task["progress"] >= 100:
        return "done"
    return "open"


def new_task(tid, prio, dur, start, deadline, tag):
    return {
        "id": tid,
        "prio": prio,
        "dur": dur,
        "start": start,
        "deadline": deadline,
        "progress": 0,
        "tag": tag,
    }


class Store:
    def __init__(self):
        self.tasks = []
        self.index = {}

    def size(self):
        return len(self.tasks)

    def is_full(self):
        return len(self.tasks) >= CAPACITY

    def find(self, tid):
        return self.index.get(tid)

    def insert(self, task):
        if self.is_full():
            return False
        if task["id"] in self.index:
            return False
        self.tasks.append(task)
        self.index[task["id"]] = task
        return True

    def remove(self, tid):
        task = self.index.get(tid)
        if task is None:
            return None
        del self.index[tid]
        position = 0
        while position < len(self.tasks):
            if self.tasks[position]["id"] == tid:
                self.tasks.pop(position)
                break
            position += 1
        return task

    def replace(self, tid, task):
        if tid not in self.index:
            return False
        self.index[tid] = task
        position = 0
        while position < len(self.tasks):
            if self.tasks[position]["id"] == tid:
                self.tasks[position] = task
                break
            position += 1
        return True

    def sorted_tasks(self):
        return sorted(self.tasks, key=lambda task: task["id"])
