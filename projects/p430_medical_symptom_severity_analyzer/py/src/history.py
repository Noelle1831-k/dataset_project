"""Undo stack storing inverse snapshots for every state transition."""


class History:
    def __init__(self):
        self.stack = []

    def record(self, action):
        self.stack.append({"kind": action["kind"], "rec": dict(action["rec"])})

    def depth(self):
        return len(self.stack)

    def undo(self, store):
        if not self.stack:
            return None, "EMPTY_HISTORY"
        action = self.stack[-1]
        kind = action["kind"]
        rec = action["rec"]
        if kind == "LOG":
            if not store.remove_id(rec["id"]):
                self.stack.pop()
                return None, "NOTFOUND"
            self.stack.pop()
            return ("LOG", rec["id"]), None
        if kind == "UPDATE":
            if not store.replace(rec):
                self.stack.pop()
                return None, "NOTFOUND"
            self.stack.pop()
            return ("UPDATE", rec["id"]), None
        if kind == "DELETE":
            if not store.restore(rec):
                return None, "CONFLICT"
            self.stack.pop()
            return ("DELETE", rec["id"]), None
        self.stack.pop()
        return None, "SYNTAX"
