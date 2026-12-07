"""Entity containers, lookup indexing and initial state for the builder."""

from parser import to_int


class Character:
    """Mutable record describing one built role-playing character."""

    __slots__ = ("cid", "name", "race", "klass", "level",
                 "str", "dex", "int", "vit", "equipped")

    def __init__(self, cid, name, race, klass):
        self.cid = cid
        self.name = name
        self.race = race
        self.klass = klass
        self.level = 1
        self.str = 10
        self.dex = 10
        self.int = 10
        self.vit = 10
        self.equipped = []

    def snapshot(self):
        """Return a plain tuple copy used by the undo stack."""
        return (self.cid, self.name, self.race, self.klass, self.level,
                self.str, self.dex, self.int, self.vit, list(self.equipped))

    def restore(self, snap):
        """Reapply a previously captured snapshot in place."""
        self.cid = snap[0]
        self.name = snap[1]
        self.race = snap[2]
        self.klass = snap[3]
        self.level = snap[4]
        self.str = snap[5]
        self.dex = snap[6]
        self.int = snap[7]
        self.vit = snap[8]
        self.equipped = list(snap[9])
        return self

    def attr_block(self):
        """Return the four allocatable attribute values in fixed order."""
        return [self.str, self.dex, self.int, self.vit]

    def equip_count(self):
        """Number of currently equipped items."""
        return len(self.equipped)


class Store:
    """Insertion-ordered character registry with a secondary dict index."""

    def __init__(self):
        self.points = 10
        self.items = []
        self.index = {}
        self.total_created = 0
        self.total_deleted = 0

    def reset(self, points):
        """Reinitialize the whole world state at a fresh point budget."""
        self.points = points
        self.items = []
        self.index = {}
        self.total_created = 0
        self.total_deleted = 0
        return self

    def lookup(self, cid):
        """Return the character or None without raising."""
        if cid is None:
            return None
        pos = self.index.get(cid)
        if pos is None:
            return None
        return self.items[pos]

    def has(self, cid):
        """Boolean membership check reusing the index."""
        pos = self.index.get(cid)
        if pos is None:
            return False
        if pos < 0 or pos >= len(self.items):
            return False
        return self.items[pos].cid == cid

    def points_if_valid(self, raw):
        """Parse a point budget token, returning -1 when out of range."""
        if not to_int(raw):
            return -1
        value = to_int(raw)
        if value < 1 or value > 100000:
            return -1
        return value

    def add(self, ch):
        """Append a new character, maintaining the id index."""
        self.index[ch.cid] = len(self.items)
        self.items.append(ch)
        self.total_created += 1
        return ch

    def remove(self, cid):
        """Delete a character and rebuild the index positions."""
        pos = self.index.get(cid)
        if pos is None:
            return None
        gone = self.items.pop(pos)
        self.index = {}
        for i in range(len(self.items)):
            self.index[self.items[i].cid] = i
        self.total_deleted += 1
        return gone

    def count(self):
        """Current live character population."""
        return len(self.items)

    def insert_at(self, pos, ch):
        """Restore a character at its original insertion slot for undo."""
        if pos < 0:
            pos = 0
        if pos > len(self.items):
            pos = len(self.items)
        self.items.insert(pos, ch)
        self.index = {}
        for i in range(len(self.items)):
            self.index[self.items[i].cid] = i
        return ch

    def scan(self):
        """Insertion-ordered iteration helper."""
        for i in range(len(self.items)):
            yield self.items[i]
