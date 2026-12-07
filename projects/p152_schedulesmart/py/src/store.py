"""Entity container for ScheduleSmart: fixed-ceiling task table plus lookups."""

MAX_TASKS = 512
HISTORY_LIMIT = 96
DAY_CAPACITY = 480
HORIZON_DAYS = 365


class Task:
    __slots__ = ("tid", "name", "dur", "deadline", "prio")

    def __init__(self, tid, name, dur, deadline, prio):
        self.tid = tid
        self.name = name
        self.dur = dur
        self.deadline = deadline
        self.prio = prio

    def as_record(self):
        return (self.tid, self.name, self.dur, self.deadline, self.prio)


class Store:
    def __init__(self):
        self.items = []

    def count(self):
        return len(self.items)

    def index_of(self, tid):
        for position in range(len(self.items)):
            if self.items[position].tid == tid:
                return position
        return -1

    def find(self, tid):
        position = self.index_of(tid)
        if position < 0:
            return None
        return self.items[position]

    def add(self, tid, name, dur, deadline, prio):
        self.items.append(Task(tid, name, dur, deadline, prio))
        return self.items[-1]

    def remove_at(self, position):
        removed = self.items[position]
        del self.items[position]
        return removed

    def snapshot(self):
        records = []
        for task in self.items:
            records.append(task.as_record())
        return records

    def restore(self, records):
        rebuilt = []
        for record in records:
            rebuilt.append(Task(record[0], record[1], record[2], record[3], record[4]))
        self.items = rebuilt

    def is_full(self):
        return len(self.items) >= MAX_TASKS
