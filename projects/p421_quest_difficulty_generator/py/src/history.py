class HistoryEntry:
    __slots__ = ("action", "before", "qid")

    def __init__(self, action, before, qid):
        self.action = action
        self.before = before
        self.qid = qid


class History:
    def __init__(self):
        self.entries = []

    def clear(self):
        self.entries = []

    def depth(self):
        return len(self.entries)

    def record(self, action, before, qid):
        item = HistoryEntry(action, before, qid)
        self.entries.append(item)

    def undo(self, store):
        if not self.entries:
            return None, None, "NO_UNDO"
        entry = self.entries.pop()
        action = entry.action
        qid = entry.qid
        if action == "ADD":
            store.remove(qid)
            return action, qid, None
        if action == "UPDATE" or action == "DELETE":
            store.put(entry.before)
            return action, qid, None
        return None, None, "NO_UNDO"
