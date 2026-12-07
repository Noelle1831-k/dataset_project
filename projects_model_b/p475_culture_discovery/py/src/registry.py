"""Indexed in-memory repository with deterministic candidate retrieval."""
from domain import CultureItem


class Registry:
    """Primary item store plus region and medium lookup indexes."""

    def __init__(self):
        self.items = {}
        self.regions = {}
        self.media = {}

    def _link(self, item):
        self.regions.setdefault(item.region, set()).add(item.ident)
        self.media.setdefault(item.medium, set()).add(item.ident)

    def _unlink(self, item):
        for index, key in ((self.regions, item.region), (self.media, item.medium)):
            bucket = index.get(key)
            if bucket is not None:
                bucket.discard(item.ident)
                if not bucket:
                    del index[key]

    def add(self, item):
        """Insert a unique item and update both indexes."""
        if item.ident in self.items:
            raise KeyError(item.ident)
        self.items[item.ident] = item
        self._link(item)

    def get(self, ident):
        """Look up an item by identity, returning None when absent."""
        return self.items.get(ident)

    def replace(self, item):
        """Replace an existing item, rebuilding its index memberships."""
        old = self.items.get(item.ident)
        if old is None:
            return False
        self._unlink(old)
        self.items[item.ident] = item
        self._link(item)
        return True

    def remove(self, ident):
        """Delete an item and return whether it existed."""
        item = self.items.pop(ident, None)
        if item is None:
            return False
        self._unlink(item)
        return True

    def all_items(self):
        """Return all items in identity order."""
        return [self.items[key] for key in sorted(self.items)]

    def candidates(self, region=None, medium=None):
        """Use indexes to narrow candidates before predicate evaluation."""
        selected = None
        if region is not None:
            selected = set(self.regions.get(region, set()))
        if medium is not None:
            medium_ids = self.media.get(medium, set())
            selected = medium_ids if selected is None else selected & medium_ids
        if selected is None:
            return self.all_items()
        return [self.items[key] for key in sorted(selected)]

    def snapshot(self):
        """Return a fully independent point-in-time copy."""
        return {key: self.items[key].clone() for key in sorted(self.items)}

    def restore(self, snapshot):
        """Replace all state from a journal snapshot."""
        self.items = {}
        self.regions = {}
        self.media = {}
        for key, item in snapshot.items():
            self.items[key] = item.clone()
            self._link(self.items[key])

    def count(self):
        """Return the number of live items."""
        return len(self.items)
