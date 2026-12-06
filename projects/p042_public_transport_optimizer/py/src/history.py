"""Inverse-operation undo log for every successful state mutation."""

from parser import MAX_HISTORY


class History:
    """Bounded stack of inverse operations, replayed by undo()."""

    def __init__(self, limit=MAX_HISTORY):
        self.entries = []
        self.limit = limit

    def record(self, kind, payload):
        if len(self.entries) >= self.limit:
            self.entries.pop(0)
        record = {"kind": kind, "payload": payload}
        self.entries.append(record)

    def undo(self, store):
        if len(self.entries) == 0:
            return None
        entry = self.entries.pop()
        kind = entry["kind"]
        payload = entry["payload"]
        if kind == "STOP_ADD":
            store.remove_stop(payload["id"])
        elif kind == "ROUTE_ADD":
            store.remove_route(payload["id"])
        elif kind == "ROUTE_UPD":
            store.add_route(dict(payload["route"]))
        else:
            store.add_route(dict(payload["route"]))
        return kind
