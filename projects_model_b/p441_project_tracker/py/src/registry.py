"""Indexed project repository with lookup helpers and counters."""

from domain import Project


class Registry:
    """Dict-backed store keyed by project id."""

    def __init__(self):
        self._items = {}

    def add(self, project):
        """Insert a project; the caller has already rejected duplicates."""
        self._items[project.pid] = project

    def get(self, pid):
        """Look up a live project or return None."""
        return self._items.get(pid)

    def remove(self, pid):
        """Delete a project and return it, or None when absent."""
        return self._items.pop(pid, None)

    def contains(self, pid):
        """Membership test without materialising the record."""
        return pid in self._items

    def size(self):
        """Number of live projects."""
        return len(self._items)

    def all_projects(self):
        """All projects ordered by id for deterministic iteration."""
        return [self._items[key] for key in sorted(self._items.keys())]

    def clone_state(self):
        """Deep copy used as a rollback snapshot."""
        return [self._items[key].clone() for key in sorted(self._items.keys())]

    def restore(self, state):
        """Replace the whole index with a cloned snapshot."""
        self._items = {}
        for project in state:
            self._items[project.pid] = project.clone()

    def status_counts(self):
        """Aggregate open/hold/done counters in one pass."""
        counts = {"OPEN": 0, "HOLD": 0, "DONE": 0}
        for project in self._items.values():
            if project.status in counts:
                counts[project.status] += 1
        return counts
