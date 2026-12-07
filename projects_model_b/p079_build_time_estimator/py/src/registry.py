"""Indexed in-memory project repository with aggregate counters."""
from domain import estimate


class Registry:
    """Dictionary-backed repository preserving immutable project entities."""

    def __init__(self):
        self._items = {}
        self._mutation_count = 0

    def add(self, project):
        """Insert an entity and return false when the identifier exists."""
        if project.ident in self._items:
            return False
        self._items[project.ident] = project
        self._mutation_count += 1
        return True

    def put(self, project):
        """Replace an existing entity without changing cardinality."""
        if project.ident not in self._items:
            return False
        self._items[project.ident] = project
        self._mutation_count += 1
        return True

    def get(self, ident):
        """Look up one entity by identifier."""
        return self._items.get(ident)

    def remove(self, ident):
        """Remove and return an entity, or None when absent."""
        project = self._items.pop(ident, None)
        if project is not None:
            self._mutation_count += 1
        return project

    def count(self):
        """Number of currently registered projects."""
        return len(self._items)

    def mutation_count(self):
        """Cumulative successful insert, replace, and remove count."""
        return self._mutation_count

    def all_projects(self):
        """Return all entities in identifier order."""
        return [self._items[key] for key in sorted(self._items)]

    def snapshot(self):
        """Capture a shallow, independent identifier-to-entity mapping."""
        return dict(self._items)

    def restore(self, snapshot):
        """Replace repository contents with a previous snapshot."""
        self._items = dict(snapshot)

    def total_minutes(self):
        """Sum current build estimates using the domain formula."""
        total = 0
        for project in self._items.values():
            total += estimate(project)[3]
        return total
