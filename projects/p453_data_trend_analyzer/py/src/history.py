"""LIFO inverse-action history used by the UNDO command."""

MAX_HISTORY = 10000


class History:
    def __init__(self):
        self.records = []

    def push_create(self, ident):
        if len(self.records) < MAX_HISTORY:
            self.records.append({"kind": "CREATE", "id": ident})

    def push_set(self, ident, info):
        if len(self.records) < MAX_HISTORY:
            self.records.append({
                "kind": "SET",
                "id": ident,
                "pos": info["pos"],
                "old_value": info["old_value"],
                "old_len": info["old_len"],
            })

    def push_delete(self, series):
        if len(self.records) < MAX_HISTORY:
            self.records.append({"kind": "DELETE", "series": series})

    def undo(self, store):
        if not self.records:
            return "EMPTY_HISTORY", 0
        record = self.records.pop()
        if record["kind"] == "CREATE":
            store.detach(record["id"])
        elif record["kind"] == "SET":
            series = store.find(record["id"])
            if series is None:
                return "NOT_FOUND", 0
            if record["pos"] == record["old_len"]:
                if series.length() > record["old_len"]:
                    series.values.pop()
            else:
                series.values[record["pos"]] = record["old_value"]
        else:
            if not store.restore(record["series"]):
                return "LIMIT", 0
        return None, len(store.items)
