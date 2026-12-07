"""Entity container, indexing helpers and capacity rules for the registry."""

MAX_RECORDS = 1000
MAX_TAGS = 8


def make_record(rid, project, module, sev, ts, msg):
    rec = {
        "id": rid,
        "project": project,
        "module": module,
        "sev": sev,
        "ts": ts,
        "msg": msg,
        "status": "open",
        "tags": [],
    }
    return rec


def clone_record(rec):
    copied = {
        "id": rec["id"],
        "project": rec["project"],
        "module": rec["module"],
        "sev": rec["sev"],
        "ts": rec["ts"],
        "msg": rec["msg"],
        "status": rec["status"],
        "tags": list(rec["tags"]),
    }
    return copied


class Store:
    def __init__(self):
        self.items = {}
        self.next_tag_serial = 0

    def has(self, rid):
        return rid in self.items

    def get(self, rid):
        return self.items.get(rid)

    def is_full(self):
        return len(self.items) >= MAX_RECORDS

    def put(self, rec):
        self.items[rec["id"]] = rec
        self.next_tag_serial += 1

    def drop(self, rid):
        rec = self.items.pop(rid, None)
        return rec

    def ids(self):
        return sorted(self.items.keys())

    def count(self):
        return len(self.items)

    def projects(self):
        seen = []
        for rid in self.ids():
            name = self.items[rid]["project"]
            if name not in seen:
                seen.append(name)
        return seen

    def filter_ids(self, project, sev, status, tag):
        out = []
        for rid in self.ids():
            rec = self.items[rid]
            if project != "*" and rec["project"] != project:
                continue
            if sev != "*" and rec["sev"] != sev:
                continue
            if status != "*" and rec["status"] != status:
                continue
            if tag != "*" and tag not in rec["tags"]:
                continue
            out.append(rid)
        return out
