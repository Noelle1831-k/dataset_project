"""Inverse-operation undo stack with bounded recording."""


class HistoryStack:
    def __init__(self):
        self.records = []

    def size(self):
        return len(self.records)

    def clear(self):
        self.records = []

    def push(self, op, task):
        self.records.append({"op": op, "task": dict(task)})
        return len(self.records)

    def peek(self):
        if not self.records:
            return None
        return self.records[-1]

    def pop(self):
        if not self.records:
            return None
        return self.records.pop()


def record_add(hist, task):
    return hist.push("ADD", task)


def record_update(hist, old):
    return hist.push("UPDATE", old)


def record_delete(hist, task):
    return hist.push("DEL", task)
