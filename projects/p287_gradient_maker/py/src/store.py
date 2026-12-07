"""Gradient entity, color container helpers and the primary keyed store."""

MAX_GRADIENTS = 64
MAX_STOPS = 8


def rgb_of(hx):
    return int(hx[0:2], 16), int(hx[2:4], 16), int(hx[4:6], 16)


def lum_of(r, g, b):
    return (299 * r + 587 * g + 114 * b) // 1000


class Gradient:
    __slots__ = ("gid", "gtype", "angle", "opacity", "stops")

    def __init__(self, gid, gtype, angle, opacity):
        self.gid = gid
        self.gtype = gtype
        self.angle = angle
        self.opacity = opacity
        self.stops = []

    def clone(self):
        other = Gradient(self.gid, self.gtype, self.angle, self.opacity)
        for s in self.stops:
            other.stops.append([s[0], s[1], s[2], s[3]])
        return other

    def find(self, pos):
        for i in range(len(self.stops)):
            if self.stops[i][0] == pos:
                return i
        return -1

    def put_stop(self, pos, hx):
        """Insert or recolor a stop; returns True when a new slot was used."""
        r, g, b = rgb_of(hx)
        idx = self.find(pos)
        if idx >= 0:
            self.stops[idx] = [pos, r, g, b]
            return False
        self.stops.append([pos, r, g, b])
        return True

    def count(self):
        return len(self.stops)

    def span(self):
        if len(self.stops) < 2:
            return 0
        low = self.stops[0][0]
        high = low
        for s in self.stops[1:]:
            if s[0] < low:
                low = s[0]
            if s[0] > high:
                high = s[0]
        return high - low

    def mean_lum(self):
        if not self.stops:
            return 0
        total = 0
        for s in self.stops:
            total += lum_of(s[1], s[2], s[3])
        return total // len(self.stops)

    def sorted_stops(self):
        return sorted(self.stops, key=lambda s: s[0])


class Store:
    __slots__ = ("data",)

    def __init__(self):
        self.data = {}

    def get(self, gid):
        return self.data.get(gid)

    def has(self, gid):
        return gid in self.data

    def create(self, gid, gtype, angle, opacity):
        g = Gradient(gid, gtype, angle, opacity)
        self.data[gid] = g
        return g

    def remove(self, gid):
        return self.data.pop(gid, None)

    def size(self):
        return len(self.data)

    def ids(self):
        return sorted(self.data.keys())

    def snapshot(self):
        return [self.data[k].clone() for k in self.ids()]

    def restore(self, snap):
        self.data = {}
        for g in snap:
            self.data[g.gid] = g.clone()
