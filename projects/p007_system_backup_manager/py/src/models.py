"""State models for the backup vault engine."""


class Snapshot:
    __slots__ = ("sid", "kind", "items", "logical", "stored", "parent", "origin")

    def __init__(self, sid, kind, items, logical, stored, parent, origin):
        self.sid = sid
        self.kind = kind
        self.items = items
        self.logical = logical
        self.stored = stored
        self.parent = parent
        self.origin = origin

    @property
    def savings(self):
        return self.logical - self.stored

    def label(self):
        if self.kind == "full":
            return "F"
        return "I%d" % self.parent


class Volume:
    __slots__ = ("vid", "name", "size", "comp", "snaps")

    def __init__(self, vid, name, size, comp):
        self.vid = vid
        self.name = name
        self.size = size
        self.comp = comp
        self.snaps = []

    def ratio(self):
        if self.comp == 1:
            return 35
        return 0

    def has_full(self):
        for s in self.snaps:
            if s.kind == "full":
                return True
        return False

    def totals(self):
        logical = 0
        stored = 0
        for s in self.snaps:
            logical += s.logical
            stored += s.stored
        return logical, stored

    def savings(self):
        logical, stored = self.totals()
        return logical - stored

    def clone_state(self):
        """Deep-ish copy used for undo bookkeeping."""
        copy = Volume(self.vid, self.name, self.size, self.comp)
        for s in self.snaps:
            copy.snaps.append(Snapshot(s.sid, s.kind, s.items, s.logical, s.stored, s.parent, s.origin))
        return copy


class Vault:
    __slots__ = ("volumes", "next_vid", "history")

    def __init__(self):
        self.volumes = {}
        self.next_vid = 1
        self.history = []

    def alloc_vid(self):
        vid = "V%d" % self.next_vid
        self.next_vid += 1
        return vid

    def find(self, vid):
        return self.volumes.get(vid)

    def find_name(self, name):
        for v in self.volumes.values():
            if v.name == name:
                return v
        return None

    def push_history(self, record):
        self.history.append(record)
        while len(self.history) > 64:
            self.history.pop(0)

    def pop_history(self):
        if not self.history:
            return None
        return self.history.pop()

    def sorted_volumes(self):
        return sorted(self.volumes.values(), key=lambda v: int(v.vid[1:]))

    def total_snaps(self):
        return sum(len(v.snaps) for v in self.volumes.values())
