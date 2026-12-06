"""Core entity containers: snapshots, volumes and the vault index."""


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
        for snap in self.snaps:
            if snap.kind == "full":
                return True
        return False

    def totals(self):
        logical = 0
        stored = 0
        for snap in self.snaps:
            logical += snap.logical
            stored += snap.stored
        return logical, stored

    def savings(self):
        logical, stored = self.totals()
        return logical - stored

    def truncate(self, sid):
        """Drop snapshots so that sid is the highest surviving index."""
        while len(self.snaps) >= sid and self.snaps:
            self.snaps.pop()


class Vault:
    __slots__ = ("volumes", "next_vid")

    def __init__(self):
        self.volumes = {}
        self.next_vid = 1

    def alloc_vid(self):
        vid = "V%d" % self.next_vid
        self.next_vid += 1
        return vid

    def find(self, vid):
        return self.volumes.get(vid)

    def find_name(self, name):
        for vol in self.volumes.values():
            if vol.name == name:
                return vol
        return None

    def remove(self, vid):
        if vid in self.volumes:
            del self.volumes[vid]
            return True
        return False

    def count_snaps(self):
        total = 0
        for vol in self.volumes.values():
            total += len(vol.snaps)
        return total
