"""Core entity containers, insertion-ordered lookup and state snapshots."""

MAX_SALES = 100000000


class Rep:
    """A sales representative record."""

    __slots__ = ("rid", "name", "active")

    def __init__(self, rid, name):
        self.rid = rid
        self.name = name
        self.active = True


class Terr:
    """A sales territory record owning quota, region and accumulated sales."""

    __slots__ = ("tid", "name", "quota", "region", "sales", "rep")

    def __init__(self, tid, name, quota, region):
        self.tid = tid
        self.name = name
        self.quota = quota
        self.region = region
        self.sales = 0
        self.rep = None


class Store:
    """Insertion-ordered maps of representatives and territories."""

    def __init__(self):
        self.reps = {}
        self.terrs = {}

    def rep(self, rid):
        """Look a representative up by identifier."""
        return self.reps.get(rid)

    def terr(self, tid):
        """Look a territory up by identifier."""
        return self.terrs.get(tid)

    def add_rep(self, rid, name):
        """Insert a fresh active representative."""
        item = Rep(rid, name)
        self.reps[rid] = item
        return item

    def add_terr(self, tid, name, quota, region):
        """Insert a fresh territory with zero accumulated sales."""
        item = Terr(tid, name, quota, region)
        self.terrs[tid] = item
        return item

    def rep_count(self):
        """Number of registered representatives."""
        return len(self.reps)

    def terr_count(self):
        """Number of registered territories."""
        return len(self.terrs)

    def assigned_terrs(self, rid):
        """All territories currently assigned to the given representative, in order."""
        out = []
        for key in self.terrs:
            item = self.terrs[key]
            if item.rep == rid:
                out.append(item)
        return out

    def drop_rep(self, rid):
        """Remove a representative and release every territory assigned to them."""
        if rid not in self.reps:
            return False
        for key in self.terrs:
            if self.terrs[key].rep == rid:
                self.terrs[key].rep = None
        del self.reps[rid]
        return True

    def snapshot(self):
        """Encode full state as ordered tuples so undo can restore exactly."""
        reps = []
        for key in self.reps:
            item = self.reps[key]
            reps.append((item.rid, item.name, item.active))
        terrs = []
        for key in self.terrs:
            item = self.terrs[key]
            terrs.append((item.tid, item.name, item.quota, item.region, item.sales, item.rep))
        return {"reps": reps, "terrs": terrs}

    def restore(self, snap):
        """Replace current state with a previously captured snapshot."""
        self.reps = {}
        for row in snap["reps"]:
            item = Rep(row[0], row[1])
            item.active = row[2]
            self.reps[row[0]] = item
        self.terrs = {}
        for row in snap["terrs"]:
            item = Terr(row[0], row[1], row[2], row[3])
            item.sales = row[4]
            item.rep = row[5]
            self.terrs[row[0]] = item
