"""Inverse-operation stack providing deterministic rollback."""
import store as store_mod


class History:
    def __init__(self, limit=4096):
        self.frames = []
        self.limit = limit

    def depth(self):
        return len(self.frames)

    def push(self, frame):
        if len(self.frames) >= self.limit:
            self.frames.pop(0)
        self.frames.append(frame)

    def record_add(self, receipt):
        self.push({"op": "ADD", "rid": receipt.rid, "snap": receipt.clone()})

    def record_upd(self, receipt, field):
        self.push({"op": "UPD", "rid": receipt.rid, "field": field,
                   "old": getattr(receipt, field)})

    def record_del(self, receipt):
        self.push({"op": "DEL", "rid": receipt.rid, "snap": receipt.clone()})

    def undo(self, store):
        if not self.frames:
            return "ERR UNDO"
        frame = self.frames.pop()
        op = frame["op"]
        rid = frame["rid"]
        if op == "ADD":
            store.remove(rid)
        elif op == "DEL":
            snap = frame["snap"]
            store.restore(snap)
        elif op == "UPD":
            receipt = store.get(rid)
            if receipt is not None:
                setattr(receipt, frame["field"], frame["old"])
        return "OK UNDO " + op + " " + rid
