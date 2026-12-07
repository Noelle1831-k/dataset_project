"""Core scale containers, id lookup, degree ordering and state snapshots."""

MAX_SCALES = 64
MAX_DEGREES = 12
MAX_HISTORY = 16


class Scale:
    def __init__(self, sid, root, lo, hi):
        self.id = sid
        self.root = root
        self.lo = lo
        self.hi = hi
        self.degrees = []

    def count(self):
        return len(self.degrees)

    def add_degree(self, semitone):
        self.degrees.append(semitone)
        self.degrees.sort()

    def remove_degree(self, index):
        del self.degrees[index]

    def replace_degree(self, index, semitone):
        self.degrees[index] = semitone
        self.degrees.sort()

    def span(self):
        if not self.degrees:
            return 0
        return 12 * (self.hi - self.lo) + self.degrees[-1] - self.degrees[0]

    def first_midi(self):
        return 12 * (self.lo + 1) + self.root + self.degrees[0]

    def last_midi(self):
        return 12 * (self.hi + 1) + self.root + self.degrees[-1]

    def copy(self):
        other = Scale(self.id, self.root, self.lo, self.hi)
        other.degrees = list(self.degrees)
        return other


class State:
    def __init__(self):
        self.scales = []

    def find(self, sid):
        for scale in self.scales:
            if scale.id == sid:
                return scale
        return None

    def occupied(self):
        return len(self.scales)

    def is_full(self):
        return len(self.scales) >= MAX_SCALES

    def insert(self, scale):
        self.scales.append(scale)
        self.scales.sort(key=lambda item: item.id)

    def snapshot(self):
        return [scale.copy() for scale in self.scales]

    def restore(self, snap):
        self.scales = [scale.copy() for scale in snap]
