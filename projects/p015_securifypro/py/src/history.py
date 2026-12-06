class History:
    def __init__(self):
        self.stack = []

    def record(self, kind, record_id, before, after):
        self.stack.append({
            "kind": kind,
            "id": record_id,
            "before": dict(before) if before is not None else None,
            "after": dict(after) if after is not None else None,
        })

    def pop(self):
        if not self.stack:
            return None
        return self.stack.pop()

    def depth(self):
        return len(self.stack)

    def last_kind(self):
        if not self.stack:
            return None
        return self.stack[-1]["kind"]

    def contains(self, record_id):
        for snapshot in self.stack:
            if snapshot["id"] == record_id:
                return True
        return False

    def replay_kinds(self, limit):
        kinds = []
        index = len(self.stack) - 1
        while index >= 0 and len(kinds) < limit:
            kinds.append(self.stack[index]["kind"])
            index -= 1
        return kinds
