"""Indexed project repository and aggregate counters."""

from domain import MAX_COLORS, MAX_PROJECTS


class Registry:
    """Owns project swatch collections and answers indexed lookups."""

    def __init__(self):
        self.projects = {}
        self.add_calls = 0
        self.remove_calls = 0

    def create(self, project_id):
        """Insert an empty project after capacity checks by the caller."""
        self.projects[project_id] = []
        return True

    def has(self, project_id):
        """Return whether a project is registered."""
        return project_id in self.projects

    def colors(self, project_id):
        """Return the mutable swatch list, or None for a missing project."""
        return self.projects.get(project_id)

    def project_count(self):
        """Number of live projects, bounded by MAX_PROJECTS."""
        return len(self.projects)

    def at_capacity(self):
        """Report whether another project may not be created."""
        return len(self.projects) >= MAX_PROJECTS

    def find(self, project_id, hex_value):
        """Locate a swatch by its stable hex identity."""
        for color in self.colors(project_id):
            if color.hex == hex_value:
                return color
        return None

    def add(self, project_id, color):
        """Append one swatch unless the collection is full."""
        bucket = self.colors(project_id)
        if bucket is None or len(bucket) >= MAX_COLORS:
            return False
        bucket.append(color)
        self.add_calls += 1
        return True

    def update(self, project_id, hex_value, weight):
        """Change an existing swatch weight in place."""
        color = self.find(project_id, hex_value)
        if color is None:
            return False
        color.weight = weight
        return True

    def remove(self, project_id, hex_value):
        """Delete a swatch while preserving list order."""
        bucket = self.colors(project_id)
        if bucket is None:
            return False
        for index, color in enumerate(bucket):
            if color.hex == hex_value:
                del bucket[index]
                self.remove_calls += 1
                return True
        return False

    def snapshot(self, project_id):
        """Capture immutable identity/weight pairs for journal replay."""
        return [(color.hex, color.weight) for color in self.colors(project_id)]

    def restore(self, project_id, pairs):
        """Replace a project with swatches rebuilt from snapshot pairs."""
        from domain import rebuild

        self.projects[project_id] = [rebuild(h, w) for h, w in pairs]
        return len(pairs)

    def total_swatches(self):
        """Aggregate counter used by diagnostics and metrics tests."""
        return sum(len(bucket) for bucket in self.projects.values())
