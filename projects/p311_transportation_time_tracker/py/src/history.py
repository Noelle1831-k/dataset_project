LIMIT = 256


class History:
    def __init__(self, limit=LIMIT):
        self.limit = limit
        self.entries = []

    def depth(self):
        return len(self.entries)

    def push(self, kind, payload):
        entry = {"kind": kind}
        for key in payload:
            entry[key] = payload[key]
        self.entries.append(entry)
        if len(self.entries) > self.limit:
            self.entries.pop(0)

    def record_add(self, rid):
        self.push("add", {"id": rid})

    def record_delete(self, rec):
        self.push("del", {"rec": rec})

    def record_update(self, rec):
        self.push("upd", {"rec": rec})

    def record_done(self, rid, prev_actual):
        self.push("done", {"id": rid, "prev": prev_actual})

    def undo(self, store):
        if not self.entries:
            return (False, store.count())
        entry = self.entries.pop()
        kind = entry["kind"]
        if kind == "add":
            store.remove(entry["id"])
        elif kind == "del":
            store.insert(entry["rec"])
        elif kind == "upd":
            store.replace(entry["rec"])
        else:
            rec = store.get(entry["id"])
            if rec is not None:
                rec["actual"] = entry["prev"]
        return (True, store.count())
