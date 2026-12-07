class History:
    def __init__(self, limit=512):
        self.limit = limit
        self.entries = []

    def record(self, action, file_id, before):
        entry = {"action": action, "file_id": file_id, "before": before}
        self.entries.append(entry)
        while len(self.entries) > self.limit:
            self.entries.pop(0)
        return entry

    def pop(self):
        if not self.entries:
            return None
        return self.entries.pop()

    def depth(self):
        return len(self.entries)

    def is_empty(self):
        return len(self.entries) == 0

    def clear(self):
        while self.entries:
            self.entries.pop()


def undo_last(store, history):
    entry = history.pop()
    if entry is None:
        return "ERR EMPTY"
    action = entry["action"]
    file_id = entry["file_id"]
    if action == "add":
        if store.remove(file_id) is None:
            return "ERR NOTFOUND"
    else:
        before = entry["before"]
        if before is None or not store.restore(before):
            return "ERR CAP"
    return "OK UNDO " + file_id
