"""LIFO mutation journal and inverse state replay."""


class History:
    def __init__(self, limit=20000):
        self.records = []
        self.limit = limit

    def remember(self, record):
        if record is None:
            return
        self.records.append(record)
        if len(self.records) > self.limit:
            del self.records[0]

    def empty(self):
        return len(self.records) == 0

    def undo(self, store):
        if self.empty():
            return "ERR NO_HISTORY"
        record = self.records.pop()
        kind = record["kind"]
        if kind == "ADD":
            store.remove(record["id"])
        elif kind == "UPDATE":
            note = store.get(record["id"])
            if note is not None:
                note.score = record["old_score"]
                note.lines = record["old_lines"]
        elif kind == "DEL":
            store.add(record["note"])
        elif kind == "BATCH":
            for ident, old_score in record["changes"]:
                note = store.get(ident)
                if note is not None:
                    note.score = old_score
        return f"OK UNDO {kind} {record['id']}"

    def size(self):
        return len(self.records)
