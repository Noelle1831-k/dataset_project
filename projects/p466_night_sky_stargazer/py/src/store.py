"""In-memory star catalog with constellation indexing and undo bookkeeping."""

class Star:
    """A single celestial record; magnitude is brightness times 100."""

    def __init__(self, sid, name, mag, ra, dec, cons):
        self.sid = sid
        self.name = name
        self.mag = mag
        self.ra = ra
        self.dec = dec
        self.cons = cons

    def clone(self):
        return Star(self.sid, self.name, self.mag, self.ra, self.dec, self.cons)

    def same_as(self, other):
        if other is None:
            return False
        return (self.mag == other.mag and self.ra == other.ra
                and self.dec == other.dec and self.cons == other.cons)

class Store:
    """Dictionary backed catalog plus a mutation journal."""

    def __init__(self):
        self.stars = {}
        self.journal = []
        self.cons_cache = {}

    def size(self):
        return len(self.stars)

    def get(self, sid):
        if sid in self.stars:
            return self.stars[sid]
        return None

    def put(self, star):
        self.stars[star.sid] = star
        self.cons_cache = {}

    def drop(self, sid):
        if sid in self.stars:
            del self.stars[sid]
            self.cons_cache = {}
            return True
        return False

    def constellation_map(self):
        """Lazily rebuild the constellation -> id list index."""
        if len(self.cons_cache) == 0 and len(self.stars) > 0:
            for star in self.stars.values():
                bucket = self.cons_cache.get(star.cons)
                if bucket is None:
                    bucket = []
                    self.cons_cache[star.cons] = bucket
                bucket.append(star.sid)
        return self.cons_cache

    def ids_for(self, cons):
        if cons == "*":
            return sorted(self.stars.keys())
        table = self.constellation_map()
        return sorted(table.get(cons, []))

class Action:
    """One reversible mutation: kind is ADD, UPDATE or DEL."""

    def __init__(self, kind, star, previous):
        self.kind = kind
        self.star = star
        self.previous = previous
