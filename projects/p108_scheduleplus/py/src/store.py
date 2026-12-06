"""Entity container with lookup, cloning and snapshot support."""


class TaskStore:
    def __init__(self):
        self.tasks = {}
        self.seq = 0

    def clone_task(self, task):
        return {
            "id": task["id"],
            "title": task["title"],
            "priority": task["priority"],
            "start": task["start"],
            "duration": task["duration"],
        }

    def clear(self):
        self.tasks = {}
        self.seq = 0

    def size(self):
        return len(self.tasks)

    def has(self, tid):
        return tid in self.tasks

    def get(self, tid):
        return self.tasks.get(tid)

    def put(self, task):
        self.tasks[task["id"]] = task
        self.seq += 1
        return task

    def remove(self, tid):
        if tid not in self.tasks:
            return False
        del self.tasks[tid]
        self.seq += 1
        return True

    def all_tasks(self):
        out = []
        for tid in self.tasks:
            out.append(self.tasks[tid])
        return out

    def snapshot(self):
        out = {}
        for tid in self.tasks:
            out[tid] = self.clone_task(self.tasks[tid])
        return out

    def restore(self, snap):
        self.tasks = {}
        for tid in snap:
            self.tasks[tid] = self.clone_task(snap[tid])
        self.seq += 1


def end_of(task):
    return task["start"] + task["duration"]
