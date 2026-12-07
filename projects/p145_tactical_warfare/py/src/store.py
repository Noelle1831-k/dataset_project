"""Core battlefield containers, unit records and roster indexing."""

INF = 0
CAV = 1
ART = 2

MAX_CAP = 64


class Unit:
    __slots__ = ("uid", "side", "kind", "x", "y", "hp", "atk", "mov", "active")

    def __init__(self, uid, side, kind, x, y, hp, atk, mov):
        self.uid = uid
        self.side = side
        self.kind = kind
        self.x = x
        self.y = y
        self.hp = hp
        self.atk = atk
        self.mov = mov
        self.active = 0

    def score(self):
        base = self.hp * 10 + self.atk * 3 + self.mov * 2
        return base + (5 if self.active else 0)

    def snapshot(self):
        return (self.uid, self.side, self.kind, self.x, self.y,
                self.hp, self.atk, self.mov, self.active)


class Battlefield:
    def __init__(self):
        self.reset(0, 0, 0, False)

    def reset(self, width, height, capacity, initialized=True):
        self.width = width
        self.height = height
        self.capacity = capacity
        self.units = {}
        self.order = []
        self.tick = 0
        self.kills = 0
        self.initialized = initialized

    def size(self):
        return len(self.order)

    def get(self, uid):
        return self.units.get(uid)

    def exists(self, uid):
        return uid in self.units

    def add(self, unit):
        self.units[unit.uid] = unit
        self.order.append(unit.uid)

    def remove(self, uid):
        if uid not in self.units:
            return False
        del self.units[uid]
        self.order.remove(uid)
        return True

    def restore(self, snapshot):
        unit = Unit(snapshot[0], snapshot[1], snapshot[2], snapshot[3],
                    snapshot[4], snapshot[5], snapshot[6], snapshot[7])
        unit.active = snapshot[8]
        if unit.uid in self.units:
            self.units[unit.uid] = unit
        else:
            self.units[unit.uid] = unit
            self.order.append(unit.uid)

    def occupants(self, x, y):
        for uid in self.order:
            unit = self.units.get(uid)
            if unit is not None and unit.x == x and unit.y == y:
                return unit
        return None

    def live(self):
        out = []
        for uid in self.order:
            unit = self.units.get(uid)
            if unit is not None:
                out.append(unit)
        return out
