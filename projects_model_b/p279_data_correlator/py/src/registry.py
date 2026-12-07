"""Indexed in-memory repository with revisioned snapshots."""

from domain import Series, snapshot_payload


class Repository:
    """Small ordered repository keyed by stable series id."""

    def __init__(self):
        self._items = {}
        self.revision = 0

    def count(self):
        """Return the number of live series."""
        return len(self._items)

    def contains(self, ident):
        """Return whether an id is currently registered."""
        return ident in self._items

    def get(self, ident):
        """Return a live series or None."""
        return self._items.get(ident)

    def add(self, series):
        """Insert a series and advance the revision."""
        self._items[series.ident] = series
        self.revision += 1

    def remove(self, ident):
        """Delete a series and advance the revision."""
        del self._items[ident]
        self.revision += 1

    def commit(self):
        """Advance the revision after in-place mutation."""
        self.revision += 1

    def all_series(self):
        """Return live entities in registration order."""
        return list(self._items.values())

    def ids(self):
        """Return the ordered id index."""
        return list(self._items.keys())

    def snapshot(self):
        """Freeze all series and the current revision for rollback."""
        return {
            "revision": self.revision,
            "items": snapshot_payload(self.all_series()),
        }

    def restore(self, payload):
        """Replay a previously frozen repository state."""
        restored = {}
        for item in payload["items"]:
            restored[item.ident] = item.copy()
        self._items = restored
        self.revision = payload["revision"]


def new_series_repository():
    """Create an empty repository (kept explicit for symmetry)."""
    return Repository()


def require_series(repository, ident):
    """Lookup helper returning a typed Series or None."""
    return repository.get(ident)


def series_or_none(repository, ident):
    """Alias helper used by query operations."""
    return repository.get(ident)


def copy_series(repository, ident):
    """Return a detached copy for diagnostics and tests."""
    item = repository.get(ident)
    return item.copy() if item is not None else None


def live_series_count(repository):
    """Aggregate counter wrapper used by the router."""
    return repository.count()


def known_series_ids(repository):
    """Return the registry's ordered key view."""
    return repository.ids()


def blank_series(ident, name, group):
    """Build an empty series without mutating the repository."""
    return Series(ident=ident, name=name, group=group)
