"""Task entity model, indexed store and snapshot/restore support."""

STATUS_OPEN = "OPEN"
STATUS_ACTIVE = "ACTIVE"
STATUS_DONE = "DONE"
MAX_TASKS = 512
NO_DAY = -1


class Task:
    """A single tracked office task with integer-only bookkeeping."""

    __slots__ = (
        "tid", "name", "category", "deadline",
        "estimate", "spent", "status", "done_day",
    )

    def __init__(self, tid, name, category, deadline, estimate):
        self.tid = tid
        self.name = name
        self.category = category
        self.deadline = deadline
        self.estimate = estimate
        self.spent = 0
        self.status = STATUS_OPEN
        self.done_day = NO_DAY

    def is_finished(self):
        return self.status == STATUS_DONE

    def is_overdue(self):
        if self.status != STATUS_DONE:
            return False
        return self.done_day > self.deadline

    def to_row(self):
        return [
            self.tid, self.name, self.category, self.deadline,
            self.estimate, self.spent, self.status, self.done_day,
        ]

    @staticmethod
    def from_row(row):
        task = Task(row[0], row[1], row[2], row[3], row[4])
        task.spent = row[5]
        task.status = row[6]
        task.done_day = row[7]
        return task


class Store:
    """Ordered task container with an id index and O(1) duplicate checks."""

    def __init__(self):
        self.tasks = []
        self.index = {}
        self.mutations = 0

    def size(self):
        return len(self.tasks)

    def has(self, tid):
        return tid in self.index

    def find(self, tid):
        if tid not in self.index:
            return None
        return self.tasks[self.index[tid]]

    def insert(self, task):
        if self.has(task.tid) or len(self.tasks) >= MAX_TASKS:
            return False
        self.index[task.tid] = len(self.tasks)
        self.tasks.append(task)
        self.mutations += 1
        return True

    def remove(self, tid):
        pos = self.index.get(tid)
        if pos is None:
            return False
        self.tasks.pop(pos)
        self._reindex_from(pos)
        self.mutations += 1
        return True

    def _reindex_from(self, start):
        idx = start
        while idx < len(self.tasks):
            self.index[self.tasks[idx].tid] = idx
            idx += 1

    def snapshot(self):
        return [task.to_row() for task in self.tasks]

    def restore(self, rows):
        self.tasks = [Task.from_row(row) for row in rows]
        self.index = {}
        self._reindex_from(0)

    def status_counts(self):
        counts = {STATUS_OPEN: 0, STATUS_ACTIVE: 0, STATUS_DONE: 0}
        for task in self.tasks:
            counts[task.status] += 1
        return counts
