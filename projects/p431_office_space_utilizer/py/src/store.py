"""Room entity container and identifier indexing for the utilizer engine."""

MAX_ROOMS = 1000


class Room(object):
    def __init__(self, rid, zone, capacity, area):
        self.id = rid
        self.zone = zone
        self.capacity = capacity
        self.area = area
        self.occupancy = 0

    def bps(self):
        if self.capacity <= 0:
            return 0
        return (self.occupancy * 10000) // self.capacity

    def idle(self):
        return self.capacity - self.occupancy

    def snapshot(self):
        return {
            "id": self.id,
            "zone": self.zone,
            "capacity": self.capacity,
            "area": self.area,
            "occupancy": self.occupancy,
        }


class Store(object):
    def __init__(self):
        self.index = {}

    def size(self):
        return len(self.index)

    def get(self, rid):
        return self.index.get(rid)

    def has(self, rid):
        return rid in self.index

    def full(self):
        return len(self.index) >= MAX_ROOMS

    def insert(self, room):
        if room.id in self.index:
            return False
        self.index[room.id] = room
        return True

    def drop(self, rid):
        if rid not in self.index:
            return None
        room = self.index.pop(rid)
        return room

    def rooms(self):
        keys = sorted(self.index.keys())
        out = []
        for key in keys:
            out.append(self.index[key])
        return out

    def snapshot(self, rid):
        room = self.index.get(rid)
        if room is None:
            return None
        return room.snapshot()

    def restore(self, snap):
        room = Room(snap["id"], snap["zone"], snap["capacity"], snap["area"])
        room.occupancy = snap["occupancy"]
        self.index[room.id] = room
        return room
