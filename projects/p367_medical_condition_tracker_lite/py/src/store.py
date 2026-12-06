"""Entity containers, id allocation and indexed lookup."""

from parser import is_token


class Condition:
    """One tracked medical condition with its symptom log."""

    def __init__(self, cid, name, severity, duration, symptom):
        self.id = cid
        self.name = name
        self.severity = severity
        self.duration = duration
        self.symptom = symptom
        self.status = "ACTIVE"
        self.logs = []

    def clone(self):
        """Deep copy used by the undo stack."""
        other = Condition(self.id, self.name, self.severity, self.duration, self.symptom)
        other.status = self.status
        other.logs = [(s, d, sym) for (s, d, sym) in self.logs]
        return other

    def log_count(self):
        return len(self.logs)


class Store:
    """Ordered registry of conditions keyed by ascending id."""

    def __init__(self):
        self.items = {}
        self.order = []
        self.next_id = 1
        self.by_name = {}

    def reset(self):
        self.items = {}
        self.order = []
        self.next_id = 1
        self.by_name = {}

    def name_taken(self, name):
        return name in self.by_name

    def allocate(self):
        cid = self.next_id
        self.next_id += 1
        return cid

    def insert(self, cond):
        self.items[cond.id] = cond
        self.order.append(cond.id)
        self.by_name[cond.name] = cond.id
        if cond.id >= self.next_id:
            self.next_id = cond.id + 1
        return cond

    def get(self, cid):
        return self.items.get(cid)

    def remove(self, cid):
        cond = self.items.get(cid)
        if cond is None:
            return None
        del self.items[cid]
        if cond.name in self.by_name:
            del self.by_name[cond.name]
        kept = []
        for cur in self.order:
            if cur != cid:
                kept.append(cur)
        self.order = kept
        return cond

    def all_ids(self):
        return [cid for cid in self.order if cid in self.items]

    def selected(self, mode):
        """Return conditions matching an ACTIVE/RESOLVED/ALL filter."""
        rows = []
        for cid in self.all_ids():
            cond = self.items[cid]
            if mode == "ALL":
                rows.append(cond)
            elif cond.status == mode:
                rows.append(cond)
        return rows

    def snapshot(self):
        """Serialise every condition plus the id cursor."""
        data = {"next_id": self.next_id, "order": list(self.order), "items": {}}
        for cid in self.order:
            if cid in self.items:
                data["items"][cid] = self.items[cid].clone()
        return data

    def restore(self, data):
        self.reset()
        self.next_id = data["next_id"]
        for cid in data["order"]:
            if cid in data["items"]:
                cond = data["items"][cid].clone()
                self.insert(cond)
        self.next_id = data["next_id"]
