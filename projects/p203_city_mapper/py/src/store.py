"""Core leg container and identifier allocation for the route network."""

from parser import MODES

CAPACITY = 8192


class Leg:
    __slots__ = ("leg_id", "mode", "src", "dst", "dist", "dur")

    def __init__(self, leg_id, mode, src, dst, dist, dur):
        self.leg_id = leg_id
        self.mode = mode
        self.src = src
        self.dst = dst
        self.dist = dist
        self.dur = dur

    def copy(self):
        return Leg(self.leg_id, self.mode, self.src, self.dst, self.dist, self.dur)


class Store:
    def __init__(self):
        self.legs = {}
        self.next_id = 1

    def size(self):
        return len(self.legs)

    def alloc(self, mode, src, dst, dist, dur):
        """Create a leg with a fresh monotonic identifier."""
        leg = Leg(self.next_id, mode, src, dst, dist, dur)
        self.next_id += 1
        self.legs[leg.leg_id] = leg
        return leg

    def find(self, leg_id):
        return self.legs.get(leg_id)

    def drop(self, leg_id):
        if leg_id in self.legs:
            return self.legs.pop(leg_id)
        return None

    def restore(self, leg):
        self.legs[leg.leg_id] = leg

    def ordered(self):
        """All live legs by ascending identifier."""
        return [self.legs[key] for key in sorted(self.legs.keys())]

    def by_mode(self, mode):
        result = []
        for leg in self.ordered():
            if leg.mode == mode:
                result.append(leg)
        return result

    def touch(self, leg_id, dist, dur):
        leg = self.legs.get(leg_id)
        if leg is None:
            return False
        leg.dist = dist
        leg.dur = dur
        return True

    def mode_label(self, mode):
        if 0 <= mode < len(MODES):
            return MODES[mode]
        return "?"
