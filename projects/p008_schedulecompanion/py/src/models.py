"""Data models and fixed formatting helpers for ScheduleCompanion."""


class Task:
    def __init__(self, tid, title, priority, duration):
        self.tid = tid
        self.title = title
        self.priority = priority
        self.duration = duration
        self.slot = 0
        self.progress = 0

    def clone(self):
        copy = Task(self.tid, self.title, self.priority, self.duration)
        copy.slot = self.slot
        copy.progress = self.progress
        return copy

    def restore(self, other):
        self.title = other.title
        self.priority = other.priority
        self.duration = other.duration
        self.slot = other.slot
        self.progress = other.progress

    def status(self):
        if self.progress >= 100:
            return "done"
        if self.progress >= 70:
            return "progressing"
        if self.progress >= 30:
            return "active"
        return "plan"

    def end(self):
        if self.slot <= 0:
            return 0
        return self.slot + self.duration


STATUSES = ["plan", "active", "progressing", "done"]


def is_status(name):
    return name in STATUSES


def fmt2(value):
    v = 0.0 if abs(value) < 1e-9 else value
    return "{:.2f}".format(v)


def parse_int(token):
    if token is None or len(token) == 0:
        return None
    start = 0
    if token[0] == "-" or token[0] == "+":
        if len(token) == 1:
            return None
        start = 1
    for i in range(start, len(token)):
        ch = token[i]
        if ch < "0" or ch > "9":
            return None
    return int(token)


def check_range(value, lo, hi):
    return value is not None and lo <= value <= hi
