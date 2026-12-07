"""Core task container, insertion index and snapshot support for undo."""


class Task:
    def __init__(self, task_id, title, category, priority, duration, start):
        self.task_id = task_id
        self.title = title
        self.category = category
        self.priority = priority
        self.duration = duration
        self.start = start

    def to_tuple(self):
        return (self.task_id, self.title, self.category,
                self.priority, self.duration, self.start)

    def render(self):
        return "T %s %s %d %d %d" % (self.task_id, self.category,
                                     self.priority, self.duration, self.start)


def task_from_tuple(row):
    return Task(row[0], row[1], row[2], row[3], row[4], row[5])


class Store:
    def __init__(self):
        self.tasks = {}
        self.ids = []

    def size(self):
        return len(self.ids)

    def find(self, task_id):
        return self.tasks.get(task_id)

    def add(self, task):
        if task.task_id not in self.tasks:
            self.ids.append(task.task_id)
        self.tasks[task.task_id] = task

    def remove(self, task_id):
        if task_id in self.tasks:
            del self.tasks[task_id]
        if task_id in self.ids:
            self.ids.remove(task_id)

    def ordered(self):
        return [self.tasks[key] for key in self.ids]

    def scheduled(self):
        return [self.tasks[key] for key in self.ids if self.tasks[key].start >= 0]

    def snapshot(self):
        return [self.tasks[key].to_tuple() for key in self.ids]

    def restore(self, state):
        self.tasks = {}
        self.ids = []
        for row in state:
            self.add(task_from_tuple(row))

    def overlaps(self, start, duration, skip_id):
        for task in self.ordered():
            if task.task_id == skip_id:
                continue
            if task.start < 0:
                continue
            if start < task.start + task.duration and task.start < start + duration:
                return True
        return False
