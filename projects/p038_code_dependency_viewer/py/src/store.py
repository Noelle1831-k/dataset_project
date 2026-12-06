class Store:
    def __init__(self):
        self.mods = {}
        self.order = []
        self.edges = []

    def has(self, mid):
        return mid in self.mods

    def get(self, mid):
        return self.mods.get(mid, None)

    def count(self):
        return len(self.mods)

    def add_mod(self, mid, name, kind, lines):
        self.mods[mid] = {"id": mid, "name": name, "kind": kind, "lines": lines}
        self.order.append(mid)

    def del_mod(self, mid):
        self.mods.pop(mid, None)
        i = 0
        while i < len(self.order):
            if self.order[i] == mid:
                del self.order[i]
                break
            i += 1

    def edge_index(self, a, b):
        i = 0
        while i < len(self.edges):
            e = self.edges[i]
            if e[0] == a and e[1] == b:
                return i
            i += 1
        return -1

    def add_edge(self, a, b):
        self.edges.append([a, b])

    def drop_incident(self, mid):
        keep = []
        removed = 0
        for e in self.edges:
            if e[0] == mid or e[1] == mid:
                removed += 1
            else:
                keep.append(e)
        self.edges = keep
        return removed

    def ids(self):
        return sorted(self.mods.keys())

    def clone(self):
        other = Store()
        for mid in self.order:
            src = self.mods[mid]
            other.mods[mid] = {
                "id": src["id"],
                "name": src["name"],
                "kind": src["kind"],
                "lines": src["lines"],
            }
            other.order.append(mid)
        for e in self.edges:
            other.edges.append([e[0], e[1]])
        return other
