class ActionHistory:
    def __init__(self):
        self.actions = []

    def clear(self):
        self.actions.clear()

    def depth(self):
        return len(self.actions)

    def record(self, kind, before):
        entry = {
            "kind": kind,
            "id": before["id"] if before is not None else None,
            "before": before,
        }
        self.actions.append(entry)

    def peek(self):
        if len(self.actions) == 0:
            return None
        return self.actions[-1]

    def undo(self):
        if len(self.actions) == 0:
            return None
        entry = self.actions.pop()
        if entry["id"] is None:
            entry["id"] = entry["before"]["id"] if entry["before"] is not None else 0
        return entry

    def record_add(self, ident, before=None):
        self.record("ADD", before)
        if len(self.actions) > 0:
            self.actions[-1]["id"] = ident

    def record_change(self, kind, before):
        self.record(kind, before)
        if len(self.actions) > 0 and before is not None:
            self.actions[-1]["id"] = before["id"]

    def last_kind(self):
        entry = self.peek()
        if entry is None:
            return ""
        return entry["kind"]
