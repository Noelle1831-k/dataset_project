class Entry:
    """One ledger row: expense or income with an integer cent amount."""

    __slots__ = ("eid", "kind", "category", "amount", "note")

    def __init__(self, eid, kind, category, amount, note):
        self.eid = eid
        self.kind = kind
        self.category = category
        self.amount = amount
        self.note = note

    def clone(self):
        return Entry(self.eid, self.kind, self.category, self.amount, self.note)

    def as_line(self):
        return "E %d %s %s %d %s" % (self.eid, self.kind, self.category, self.amount, self.note or "-")


class Store:
    """Ordered entry table plus budget limit and monotonic id source."""

    def __init__(self):
        self.entries = []
        self.limit = 0
        self.next_id = 1

    def reset(self):
        self.entries = []
        self.limit = 0
        self.next_id = 1

    def snapshot(self):
        rows = [item.clone() for item in self.entries]
        return {"entries": rows, "limit": self.limit, "next_id": self.next_id}

    def restore(self, snap):
        self.entries = [item.clone() for item in snap["entries"]]
        self.limit = snap["limit"]
        self.next_id = snap["next_id"]

    def find(self, eid):
        for item in self.entries:
            if item.eid == eid:
                return item
        return None

    def find_index(self, eid):
        index = 0
        while index < len(self.entries):
            if self.entries[index].eid == eid:
                return index
            index += 1
        return -1

    def insert(self, kind, category, amount, note):
        entry = Entry(self.next_id, kind, category, amount, note)
        self.entries.append(entry)
        self.next_id += 1
        return entry

    def remove_at(self, index):
        if index < 0 or index >= len(self.entries):
            return None
        return self.entries.pop(index)

    def count(self):
        return len(self.entries)

    def category_exists(self, category):
        found = False
        for item in self.entries:
            if item.category == category:
                found = True
                break
        return found
