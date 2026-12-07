"""Indexed workspace repository with aggregate counters."""

from domain import STATUS_MERGED, STATUS_OPEN, STATUS_REVIEW, Workspace


class Registry:
    """Primary store keyed by workspace id, ordered on demand."""

    def __init__(self):
        self._items = {}

    def add(self, workspace):
        """Insert a workspace, refusing duplicate identifiers."""
        if workspace.eid in self._items:
            raise KeyError(workspace.eid)
        self._items[workspace.eid] = workspace
        return workspace

    def has(self, eid):
        """Membership probe used before mutating commands."""
        return eid in self._items

    def get(self, eid):
        """Fetch a workspace or raise KeyError for a missing id."""
        if eid not in self._items:
            raise KeyError(eid)
        return self._items[eid]

    def put(self, workspace):
        """Overwrite an existing slot (rollback restoration path)."""
        self._items[workspace.eid] = workspace
        return workspace

    def remove(self, eid):
        """Delete a slot if present; tolerant by design."""
        if eid in self._items:
            del self._items[eid]

    def all(self):
        """Return every workspace sorted by id for stable output."""
        return [self._items[key] for key in sorted(self._items)]

    def count(self):
        """Number of live workspaces."""
        return len(self._items)

    def total_lines(self):
        """Aggregate line count across the repository."""
        total = 0
        for workspace in self._items.values():
            total += workspace.lines
        return total

    def status_counts(self):
        """Bucket counts for the three lifecycle statuses."""
        buckets = {STATUS_OPEN: 0, STATUS_REVIEW: 0, STATUS_MERGED: 0}
        for workspace in self._items.values():
            if workspace.status in buckets:
                buckets[workspace.status] += 1
        return buckets
