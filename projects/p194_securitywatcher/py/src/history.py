"""Undo stack: recorded mutations replay their exact inverse state."""


class Record:
    __slots__ = ("action", "payload")

    def __init__(self, action, payload):
        self.action = action
        self.payload = payload


class History:
    def __init__(self):
        self.records = []

    def depth(self):
        return len(self.records)

    def push(self, action, payload):
        self.records.append(Record(action, payload))

    def undo(self, store):
        if not self.records:
            return None
        rec = self.records.pop()
        if rec.action == "ADD":
            store.erase(rec.payload)
        elif rec.action == "OBSERVE":
            item = store.get(rec.payload[0])
            if item is not None:
                item.risk, item.obs, item.status = rec.payload[1]
        elif rec.action == "QUARANTINE":
            item = store.get(rec.payload[0])
            if item is not None:
                item.status = rec.payload[1]
        elif rec.action == "PURGE":
            for item_id, status in rec.payload:
                item = store.get(item_id)
                if item is not None:
                    item.status = status
        return rec.action
