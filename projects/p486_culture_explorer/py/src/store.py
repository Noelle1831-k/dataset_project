"""Entity container with identifier indexing."""


class Store:
    def __init__(self):
        self.items = {}

    def size(self):
        return len(self.items)

    def has(self, wid):
        return wid in self.items

    def get(self, wid):
        if wid in self.items:
            return self.items[wid]
        return None

    def put(self, rec):
        self.items[rec["id"]] = rec

    def remove(self, wid):
        if wid in self.items:
            del self.items[wid]
            return True
        return False

    def ids(self):
        return sorted(self.items.keys())

    def ordered(self):
        out = []
        for wid in self.ids():
            out.append(self.items[wid])
        return out

    def cultures(self):
        seen = set()
        for rec in self.items.values():
            seen.add(rec["culture"])
        return seen

    def by_medium(self, medium):
        out = []
        for wid in self.ids():
            rec = self.items[wid]
            if medium == "*" or rec["medium"] == medium:
                out.append(rec)
        return out
