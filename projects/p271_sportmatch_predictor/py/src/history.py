LABELS = {
    "TEAM_NEW": "TEAM",
    "TEAM_UPDATE": "TEAM",
    "FIXTURE": "FIXTURE",
    "PREDICT": "PREDICT",
    "EVAL": "EVAL",
}


class History:
    def __init__(self):
        self.stack = []
        self.log = []
        self.counter = 0

    def record(self, kind, key, payload):
        self.counter += 1
        entry = {"kind": kind, "key": key, "payload": payload}
        self.stack.append(entry)
        self.log.append({"seq": self.counter, "kind": kind, "key": key})

    def depth(self):
        return len(self.stack)

    def undo(self, store):
        if len(self.stack) == 0:
            return None
        entry = self.stack.pop()
        kind = entry["kind"]
        key = entry["key"]
        payload = entry["payload"]
        if kind == "TEAM_NEW":
            if key in store.teams:
                del store.teams[key]
        elif kind == "TEAM_UPDATE":
            store.teams[key] = payload
        elif kind == "FIXTURE":
            if key in store.fixtures:
                del store.fixtures[key]
        elif kind == "PREDICT":
            store.clear_prediction(key)
        elif kind == "EVAL":
            store.clear_evaluation(key)
        label = LABELS[kind] if kind in LABELS else kind
        return label, key

    def recent(self, limit):
        if limit <= 0:
            return []
        start = len(self.log) - limit
        if start < 0:
            start = 0
        out = []
        idx = start
        while idx < len(self.log):
            out.append(self.log[idx])
            idx += 1
        return out


def history_lines(hist, limit):
    rows = hist.recent(limit)
    lines = ["HISTORY %d" % len(rows)]
    for row in rows:
        label = LABELS[row["kind"]] if row["kind"] in LABELS else row["kind"]
        lines.append("H %d %s %s" % (row["seq"], label, row["key"]))
    return lines
