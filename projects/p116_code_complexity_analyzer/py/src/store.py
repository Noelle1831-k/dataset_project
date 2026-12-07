"""In-memory snippet registry: entity container, lookup and capacity bookkeeping."""

FIELDS = ("loc", "branches", "loops", "depth", "dupes")


class Item:
    """One analyzed code snippet with its raw metric inputs."""

    def __init__(self, ident, name, loc, branches, loops, depth, dupes):
        self.id = ident
        self.name = name
        self.loc = loc
        self.branches = branches
        self.loops = loops
        self.depth = depth
        self.dupes = dupes

    def field(self, name):
        if name == "loc":
            return self.loc
        if name == "branches":
            return self.branches
        if name == "loops":
            return self.loops
        if name == "depth":
            return self.depth
        if name == "dupes":
            return self.dupes
        return None

    def set_field(self, name, value):
        if name == "loc":
            self.loc = value
        elif name == "branches":
            self.branches = value
        elif name == "loops":
            self.loops = value
        elif name == "depth":
            self.depth = value
        elif name == "dupes":
            self.dupes = value
        else:
            return False
        return True

    def clone(self):
        return Item(self.id, self.name, self.loc, self.branches,
                    self.loops, self.depth, self.dupes)


class Store:
    """Dict-backed registry keyed by snippet id."""

    def __init__(self, capacity=20000):
        self.capacity = capacity
        self.data = {}

    def get(self, ident):
        return self.data.get(ident)

    def has(self, ident):
        return ident in self.data

    def put(self, item):
        if len(self.data) >= self.capacity and item.id not in self.data:
            return False
        self.data[item.id] = item
        return True

    def remove(self, ident):
        if ident not in self.data:
            return None
        return self.data.pop(ident)

    def size(self):
        return len(self.data)

    def ids(self):
        return sorted(self.data.keys())

    def items_sorted(self):
        result = []
        for ident in self.ids():
            result.append(self.data[ident])
        return result


def new_store():
    return Store()
