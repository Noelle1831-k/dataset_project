"""Indexed filter repository with lookup helpers and aggregate counters."""

from domain import DEFAULT_CATEGORY, Filter, clone_filter


class Registry:
    """Primary store of filter records keyed by identifier."""

    def __init__(self):
        self.items = {}
        self.order = []
        self.registrations = 0
        self.updates = 0
        self.removals = 0

    def size(self):
        """Return the number of live records."""
        return len(self.items)

    def has(self, fid):
        """Return True when the identifier is currently registered."""
        return fid in self.items

    def get(self, fid):
        """Return the record for an identifier, or None when absent."""
        return self.items.get(fid)

    def all_ids(self):
        """Return live identifiers in insertion order."""
        return list(self.order)

    def insert(self, record):
        """Insert a new record and bump the registration counter."""
        self.items[record.fid] = record
        self.order.append(record.fid)
        self.registrations += 1

    def replace(self, record):
        """Overwrite an existing record without changing insertion order."""
        self.items[record.fid] = record
        self.updates += 1

    def delete(self, fid):
        """Remove a record and bump the removal counter."""
        if fid in self.items:
            del self.items[fid]
            self.order = [x for x in self.order if x != fid]
            self.removals += 1
            return True
        return False

    def restore(self, fid, record):
        """Reinstate a snapshot (or drop the record) during rollback replay."""
        if record is None:
            if fid in self.items:
                del self.items[fid]
            self.order = [x for x in self.order if x != fid]
            return
        if fid not in self.items:
            self.order.append(fid)
        self.items[fid] = record

    def values(self):
        """Return live records ordered by insertion sequence."""
        rows = []
        for fid in self.order:
            record = self.items.get(fid)
            if record is not None:
                rows.append(record)
        return rows

    def category_counts(self):
        """Count live records per category, sorted with '-' last."""
        counts = {}
        for record in self.values():
            key = record.category_text()
            counts[key] = counts.get(key, 0) + 1
        normal = [(k, v) for k, v in counts.items() if k != DEFAULT_CATEGORY]
        normal.sort(key=lambda pair: pair[0])
        tail = []
        if DEFAULT_CATEGORY in counts:
            tail = [(DEFAULT_CATEGORY, counts[DEFAULT_CATEGORY])]
        return normal + tail

    def style_counts(self):
        """Count live records per style in fixed enum order."""
        from domain import STYLES

        counts = {}
        for record in self.values():
            counts[record.style] = counts.get(record.style, 0) + 1
        rows = []
        for style in STYLES:
            if style in counts:
                rows.append((style, counts[style]))
        return rows


def clone(record):
    """Deep copy a record so snapshots never alias live state."""
    if record is None:
        return None
    return clone_filter(record)
