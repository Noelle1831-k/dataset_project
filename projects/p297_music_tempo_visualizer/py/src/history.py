"""Bounded undo stack with inverse-op replay."""

LABELS = {"DROP": "LOAD", "REMSAMPLE": "SAMPLE", "SET": "SET", "ADD": "DEL"}
LIMIT = 200


class History:
    def __init__(self, limit=LIMIT):
        self.records = []
        self.limit = limit

    def push(self, record):
        if record is None:
            return False
        self.records.append(record)
        while len(self.records) > self.limit:
            self.records.pop(0)
        return True

    def empty(self):
        return len(self.records) == 0

    def size(self):
        return len(self.records)

    def pop(self):
        if not self.records:
            return None
        return self.records.pop()

    def label_of(self, record):
        op = record.get("op")
        return LABELS.get(op, "NONE")

    def apply(self, store, record):
        op = record.get("op")
        tid = record.get("id")
        if op == "DROP":
            store.drop(tid)
            return True
        track = store.get(tid)
        if track is None:
            return False
        if op == "REMSAMPLE":
            return track.del_sample(record["ms"])
        if op == "SET":
            return track.set_sample(record["ms"], record["bpm"])
        if op == "ADD":
            return track.insert_sample(record["ms"], record["bpm"])
        return False
