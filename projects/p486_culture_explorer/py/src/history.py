"""Undo stack recording mutations and replaying inverse transitions."""


class History:
    def __init__(self):
        self.stack = []

    def record(self, entry):
        self.stack.append(entry)

    def depth(self):
        return len(self.stack)

    def undo(self, store):
        if not self.stack:
            return ["ERR NO_UNDO"]
        entry = self.stack.pop()
        op = entry["op"]
        wid = entry["id"]
        if op == "ADD":
            store.remove(wid)
            return ["OK UNDO ADD %s" % wid]
        if op == "UPDATE":
            rec = store.get(wid)
            if rec is not None:
                rec["score"] = entry["old"]
            return ["OK UNDO UPDATE %s" % wid]
        if op == "DEL":
            store.put(entry["rec"])
            return ["OK UNDO DEL %s" % wid]
        return ["ERR NO_UNDO"]
