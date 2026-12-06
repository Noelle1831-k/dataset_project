"""Core catalog container, observer state and integer math helpers."""

from parser import MAX_OBJECTS

MAX_HISTORY = 64


def new_object(oid, name, kind, ra, dec, mag, const):
    """Build the canonical object record."""
    return {
        "id": oid,
        "name": name,
        "kind": kind,
        "ra": ra,
        "dec": dec,
        "mag": mag,
        "const": const,
    }


def copy_object(obj):
    """Shallow copy of an object record (all fields are scalars)."""
    if obj is None:
        return None
    return {
        "id": obj["id"],
        "name": obj["name"],
        "kind": obj["kind"],
        "ra": obj["ra"],
        "dec": obj["dec"],
        "mag": obj["mag"],
        "const": obj["const"],
    }


def idiv(num, den):
    """Integer division truncating toward zero (language independent)."""
    if den == 0:
        return 0
    neg = (num < 0) != (den < 0)
    q = abs(num) // abs(den)
    if neg:
        return -q
    return q


def normalize_deg(value, span):
    """Fold an angle into [0, span) using truncating arithmetic."""
    r = value % span
    if r < 0:
        r += span
    return r


class Catalog:
    """Ordered id-indexed object store with a hard capacity."""

    def __init__(self):
        self.items = {}
        self.order = []

    def count(self):
        return len(self.order)

    def full(self):
        return len(self.order) >= MAX_OBJECTS

    def find(self, oid):
        return self.items.get(oid)

    def insert(self, obj):
        if obj["id"] in self.items:
            return False
        if self.full():
            return False
        self.items[obj["id"]] = obj
        self.order.append(obj["id"])
        return True

    def remove(self, oid):
        if oid not in self.items:
            return None
        gone = self.items.pop(oid)
        idx = 0
        while idx < len(self.order):
            if self.order[idx] == oid:
                del self.order[idx]
                break
            idx += 1
        return gone

    def ids(self):
        """Deterministic ascending id list."""
        out = sorted(self.order)
        return out

    def snapshot(self):
        """Full serialisable copy used by the undo stack."""
        return [copy_object(self.items[k]) for k in sorted(self.items)]


class Observer:
    """Observer location and UTC clock used by the visibility scan."""

    def __init__(self):
        self.lat = 0
        self.lon = 0
        self.utc = 0
        self.active = False

    def configure(self, lat, lon, utc):
        self.lat = lat
        self.lon = lon
        self.utc = utc
        self.active = True

    def lst_mdeg(self):
        """Local sidereal angle in milli-degrees."""
        return normalize_deg(self.utc * 250 + self.lon, 360000)
