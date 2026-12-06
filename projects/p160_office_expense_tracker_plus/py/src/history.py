"""Undo stack recording every state-changing command."""

MAX_HISTORY = 4096


class History:
    def __init__(self):
        self.records = []

    def depth(self):
        return len(self.records)

    def is_empty(self):
        return len(self.records) == 0

    def push(self, record):
        if len(self.records) >= MAX_HISTORY:
            self.records.pop(0)
        self.records.append(record)

    def peek(self):
        if self.is_empty():
            return None
        return self.records[-1]

    def pop(self):
        record = self.peek()
        if record is None:
            return None
        self.records.pop()
        return record

    def last_kind(self):
        record = self.peek()
        if record is None:
            return "NONE"
        return record["kind"]

    def clear(self):
        self.records.clear()
