MAX_HISTORY = 64


class HistoryEntry:
    __slots__ = ("snapshot", "label", "doc_id")

    def __init__(self, snapshot, label, doc_id):
        self.snapshot = snapshot
        self.label = label
        self.doc_id = doc_id


class History:
    def __init__(self, limit=MAX_HISTORY):
        self.limit = limit
        self.entries = []

    def record(self, store, label, doc_id):
        if self.limit < 1:
            return
        if len(self.entries) >= self.limit:
            self.entries.pop(0)
        self.entries.append(HistoryEntry(store.snapshot(), label, doc_id))

    def undo(self, store):
        if len(self.entries) == 0:
            return "ERR EMPTY"
        entry = self.entries.pop()
        store.restore(entry.snapshot)
        return "OK UNDO %s %s" % (entry.label, entry.doc_id)

    def depth(self):
        return len(self.entries)
