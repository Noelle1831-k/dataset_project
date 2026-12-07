"""Indexed mission repository and snapshot support."""


class Registry:
    """Owns all live missions keyed by their stable identifier."""

    def __init__(self):
        self._missions = {}

    def add(self, mission):
        """Insert a validated mission into the index."""
        self._missions[mission.mid] = mission

    def get(self, mid):
        """Look up a mission or return None."""
        return self._missions.get(mid)

    def all(self):
        """Return missions in insertion order."""
        return list(self._missions.values())

    def count(self):
        """Number of currently registered missions."""
        return len(self._missions)

    def snapshot(self):
        """Detached copy of the complete repository state."""
        return [mission.clone() for mission in self._missions.values()]

    def restore(self, snapshot):
        """Replace the repository contents from a journal snapshot."""
        self._missions = {mission.mid: mission for mission in snapshot}
