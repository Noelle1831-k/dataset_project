"""Session state: the stage plus the garage of rally vehicles."""

CAPACITY = 48
SEGMENT_METRES = 100


def seed_hash(vid):
    """Stable 31-bit rolling hash of a vehicle identifier."""
    h = 0
    for ch in vid:
        h = (h * 31 + ord(ch)) % 2147483647
    return h


class Store:
    """Holds the single active stage and a list of vehicle records."""

    def __init__(self):
        self.reset()

    def reset(self):
        self.initialized = False
        self.surface = 0
        self.weather = 0
        self.length = 0
        self.vehicles = []

    def stage_seed(self):
        if not self.initialized:
            return 1
        return (self.surface * 7 + self.weather * 13 + 1) * 104729 % 2147483647

    def segments_cap(self):
        if not self.initialized:
            return 0
        cap = self.length // SEGMENT_METRES
        if cap < 1:
            cap = 1
        return cap

    def find(self, vid):
        index = 0
        while index < len(self.vehicles):
            if self.vehicles[index]["vid"] == vid:
                return index
            index += 1
        return -1

    def add(self, vehicle):
        if len(self.vehicles) >= CAPACITY:
            return False
        self.vehicles.append(vehicle)
        return True

    def remove(self, vid):
        index = self.find(vid)
        if index < 0:
            return False
        self.vehicles.pop(index)
        return True

    def snapshot(self):
        records = [dict(record) for record in self.vehicles]
        return {
            "initialized": self.initialized,
            "surface": self.surface,
            "weather": self.weather,
            "length": self.length,
            "vehicles": records,
        }

    def restore(self, snap):
        self.initialized = snap["initialized"]
        self.surface = snap["surface"]
        self.weather = snap["weather"]
        self.length = snap["length"]
        self.vehicles = [dict(record) for record in snap["vehicles"]]
