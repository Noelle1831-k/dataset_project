"""In-memory task storage with stable identity lookup."""


class Task:
    def __init__(self, ident, title, priority, start, duration, tag):
        self.ident = ident
        self.title = title
        self.priority = priority
        self.start = start
        self.duration = duration
        self.tag = tag

    def finish(self):
        return self.start + self.duration

    def clone(self):
        return Task(self.ident, self.title, self.priority,
                    self.start, self.duration, self.tag)

    def fields(self):
        return (self.ident, self.priority, self.start, self.duration)


class Store:
    def __init__(self):
        self.items = {}

    def has(self, ident):
        return ident in self.items

    def get(self, ident):
        return self.items.get(ident)

    def insert(self, task):
        self.items[task.ident] = task

    def remove(self, ident):
        return self.items.pop(ident, None)

    def replace(self, task):
        self.items[task.ident] = task

    def count(self):
        return len(self.items)

    def all_tasks(self):
        return list(self.items.values())
