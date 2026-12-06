"""Entity container plus parent/child indexing for the body registry."""

from parser import KINDS

MAX_CHAIN = 10000


class Body:
    __slots__ = ("bid", "name", "kind", "parent", "orbit", "radius", "distance", "discovered")

    def __init__(self, bid, name, kind, parent, orbit, radius, distance, discovered):
        self.bid = bid
        self.name = name
        self.kind = kind
        self.parent = parent
        self.orbit = orbit
        self.radius = radius
        self.distance = distance
        self.discovered = discovered

    def clone(self):
        return Body(self.bid, self.name, self.kind, self.parent,
                    self.orbit, self.radius, self.distance, self.discovered)

    def row(self):
        return [self.bid, self.name, self.kind, self.parent,
                str(self.orbit), str(self.radius), str(self.distance), str(self.discovered)]

    def raw_field(self, field):
        if field == "orbit_days":
            return self.orbit
        if field == "radius_km":
            return self.radius
        if field == "distance_km":
            return self.distance
        return self.discovered

    def set_field(self, field, value):
        if field == "name":
            self.name = value
        elif field == "kind":
            self.kind = value
        elif field == "parent":
            self.parent = value
        elif field == "orbit_days":
            self.orbit = value
        elif field == "radius_km":
            self.radius = value
        elif field == "distance_km":
            self.distance = value
        else:
            self.discovered = value


class Store:
    def __init__(self):
        self.bodies = {}

    def get(self, bid):
        return self.bodies.get(bid)

    def has(self, bid):
        return bid in self.bodies

    def insert(self, body):
        self.bodies[body.bid] = body

    def remove(self, bid):
        self.bodies.pop(bid, None)

    def sorted_bodies(self):
        return [self.bodies[key] for key in sorted(self.bodies.keys())]

    def children(self, bid):
        found = []
        for body in self.bodies.values():
            if body.parent == bid:
                found.append(body.bid)
        return sorted(found)

    def has_children(self, bid):
        return len(self.children(bid)) > 0

    def chain(self, bid):
        path = []
        cursor = bid
        steps = 0
        while cursor != "-" and steps < MAX_CHAIN:
            path.append(cursor)
            body = self.bodies.get(cursor)
            if body is None:
                return None
            cursor = body.parent
            steps += 1
        path.append("-")
        return path

    def depth(self, bid):
        path = self.chain(bid)
        if path is None:
            return 0
        return len(path) - 1

    def kind_counts(self):
        tally = {}
        for kind in KINDS:
            tally[kind] = 0
        for body in self.bodies.values():
            tally[body.kind] = tally.get(body.kind, 0) + 1
        return tally
