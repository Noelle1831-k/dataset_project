"""Undo journal: action recording plus inverse state replay."""

from store import make_flow, risk_score

HISTORY_LIMIT = 128


class Journal:
    def __init__(self):
        self.stack = []

    def depth(self):
        return len(self.stack)

    def _push(self, entry):
        self.stack.append(entry)
        if len(self.stack) > HISTORY_LIMIT:
            self.stack = self.stack[1:]

    def record_add(self, flow):
        snapshot = dict(flow)
        self._push({"op": "ADD", "id": snapshot["id"], "flow": snapshot})

    def record_update(self, flow_id, nbytes, flags):
        self._push({"op": "UPD", "id": flow_id, "bytes": nbytes, "flags": flags})

    def record_delete(self, flow):
        snapshot = dict(flow)
        self._push({"op": "DEL", "id": snapshot["id"], "flow": snapshot})

    def undo(self, store):
        if not self.stack:
            return ("ERR UNDO", None, 0, 0)
        entry = self.stack.pop()
        op = entry["op"]
        flow_id = entry["id"]
        if op == "ADD":
            store.remove(flow_id)
            return (None, op, flow_id, 0)
        if op == "UPD":
            flow = store.get(flow_id)
            if flow is None:
                return ("ERR NOENT", None, 0, 0)
            flow["bytes"] = entry["bytes"]
            flow["flags"] = entry["flags"]
            return (None, op, flow_id, risk_score(flow))
        flow = store.get(flow_id)
        if flow is None:
            flow = make_flow(
                entry["flow"]["id"],
                entry["flow"]["src"],
                entry["flow"]["dst"],
                entry["flow"]["port"],
                entry["flow"]["bytes"],
                entry["flow"]["flags"],
            )
            store.insert(flow)
        return (None, op, flow_id, risk_score(flow))
