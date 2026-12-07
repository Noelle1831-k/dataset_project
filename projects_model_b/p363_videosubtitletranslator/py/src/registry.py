"""Indexed project repository with aggregate counters."""


class Registry:
    """Dictionary backed store that always exposes deterministic ordering."""

    def __init__(self):
        self._items = {}
        self.added = 0
        self.removed = 0

    def add(self, project):
        """Insert a project, refusing duplicate identifiers."""
        if project.pid in self._items:
            return False
        self._items[project.pid] = project
        self.added += 1
        return True

    def get(self, pid):
        """Look up a project or return None."""
        return self._items.get(pid)

    def remove(self, pid):
        """Delete a project and report whether it existed."""
        if pid not in self._items:
            return False
        del self._items[pid]
        self.removed += 1
        return True

    def count(self):
        """Number of live projects."""
        return len(self._items)

    def ids_sorted(self):
        """Identifier list in ascending lexical order."""
        return sorted(self._items.keys())

    def all_sorted(self):
        """All projects ordered by identifier."""
        return [self._items[pid] for pid in self.ids_sorted()]

    def totals(self):
        """Aggregate (count, cues, chars, cost) across the registry."""
        count = 0
        cues = 0
        chars = 0
        cost = 0
        for pid in self.ids_sorted():
            project = self._items[pid]
            count += 1
            cues += project.cues
            chars += project.chars
            cost += project.cost
        return count, cues, chars, cost

    def by_status(self, status):
        """Collect projects sharing one lifecycle status."""
        return [p for p in self.all_sorted() if p.status == status]

    def count_status(self, status):
        """Count projects in a status without building a list."""
        total = 0
        for project in self._items.values():
            if project.status == status:
                total += 1
        return total
