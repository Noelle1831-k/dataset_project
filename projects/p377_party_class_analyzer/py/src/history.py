"""Undo stack: records actions and replays their inverse transitions."""

HISTORY_LIMIT = 64


class History:
    def __init__(self):
        self.records = []

    def clear(self):
        self.records = []

    def size(self):
        return len(self.records)

    def push(self, record):
        if len(self.records) >= HISTORY_LIMIT:
            self.records.pop(0)
        self.records.append(record)

    def push_pick(self, cid):
        self.push({"kind": "PICK", "cid": cid})

    def push_drop(self, cid, index):
        self.push({"kind": "DROP", "cid": cid, "index": index})

    def push_update(self, cid, item):
        self.push({
            "kind": "UPDATE",
            "cid": cid,
            "atk": item.atk,
            "dfn": item.dfn,
            "util": item.util,
            "cost": item.cost,
        })

    def undo(self, store):
        if not self.records:
            return "ERR UNDO"
        record = self.records.pop()
        kind = record["kind"]
        cid = record["cid"]
        if kind == "PICK":
            index = store.party_index(cid)
            if index >= 0:
                store.party.pop(index)
        elif kind == "DROP":
            store.insert_party(cid, record["index"])
        elif kind == "UPDATE":
            item = store.find(cid)
            if item is None:
                return "ERR UNDO"
            item.atk = record["atk"]
            item.dfn = record["dfn"]
            item.util = record["util"]
            item.cost = record["cost"]
        return "OK UNDO %s id=%s" % (kind, cid)
