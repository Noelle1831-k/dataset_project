"""Task container with a per-day ordered index."""

DAY_COUNT = 7


def make_task(task_id, title, day, start, dur, prio):
    """Build the canonical task record (plain dict keeps ports simple)."""
    return {
        "id": task_id,
        "title": title,
        "day": day,
        "start": start,
        "dur": dur,
        "prio": prio,
        "status": "OPEN",
    }


def clone_task(task):
    return {
        "id": task["id"],
        "title": task["title"],
        "day": task["day"],
        "start": task["start"],
        "dur": task["dur"],
        "prio": task["prio"],
        "status": task["status"],
    }


def task_end(task):
    return task["start"] + task["dur"]


class Store:
    """Dict lookup plus one sorted id list per weekday."""

    def __init__(self):
        self.tasks = {}
        self.by_day = [[] for _ in range(DAY_COUNT)]

    def has(self, task_id):
        return task_id in self.tasks

    def get(self, task_id):
        return self.tasks.get(task_id)

    def size(self):
        return len(self.tasks)

    def ids(self):
        return list(self.tasks.keys())

    def add(self, task):
        """Insert the task and keep the day index ordered by (start, id)."""
        key = (task["start"], task["id"])
        bucket = self.by_day[task["day"]]
        pos = 0
        while pos < len(bucket):
            other = self.tasks[bucket[pos]]
            if (other["start"], other["id"]) > key:
                break
            pos += 1
        bucket.insert(pos, task["id"])
        self.tasks[task["id"]] = task

    def remove(self, task_id):
        task = self.tasks.get(task_id)
        if task is None:
            return None
        del self.tasks[task_id]
        bucket = self.by_day[task["day"]]
        for index in range(len(bucket)):
            if bucket[index] == task_id:
                del bucket[index]
                break
        return task

    def reindex(self, task_id, old_day):
        """Move an edited task back into its (possibly new) day bucket."""
        bucket = self.by_day[old_day]
        for index in range(len(bucket)):
            if bucket[index] == task_id:
                del bucket[index]
                break
        task = self.tasks[task_id]
        key = (task["start"], task_id)
        target = self.by_day[task["day"]]
        pos = 0
        while pos < len(target):
            other = self.tasks[target[pos]]
            if (other["start"], other["id"]) > key:
                break
            pos += 1
        target.insert(pos, task_id)

    def day_tasks(self, day):
        return [self.tasks[task_id] for task_id in self.by_day[day]]

    def all_tasks(self):
        return [self.tasks[task_id] for task_id in sorted(self.tasks.keys())]
