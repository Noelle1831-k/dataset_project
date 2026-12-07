"""Indexed repository for recognized scenes."""

from domain import scene_from_record, scene_record


class Registry:
    """Identifier-indexed scene store with aggregate counters."""

    def __init__(self):
        self._items = {}

    def add(self, scene):
        """Insert a scene and reject duplicate identifiers."""
        if scene.ident in self._items:
            return False
        self._items[scene.ident] = scene
        return True

    def replace(self, scene):
        """Replace the scene stored under an existing identifier."""
        if scene.ident not in self._items:
            return False
        self._items[scene.ident] = scene
        return True

    def remove(self, ident):
        """Remove and return a scene, or None when absent."""
        if ident not in self._items:
            return None
        return self._items.pop(ident)

    def get(self, ident):
        """Look up one scene by identifier."""
        return self._items.get(ident)

    def count(self):
        """Number of registered scenes."""
        return len(self._items)

    def total_duration(self):
        """Aggregate duration across the registry."""
        total = 0
        for scene in self._items.values():
            total += scene.duration
        return total

    def list_all(self):
        """Return every scene in identifier order."""
        result = []
        for ident in sorted(self._items):
            result.append(self._items[ident])
        return result

    def snapshot(self):
        """Copy primitive scene records for a journal frame."""
        state = {}
        for ident, scene in self._items.items():
            state[ident] = scene_record(scene)
        return state

    def restore(self, state):
        """Replace all contents from a primitive snapshot."""
        self._items = {}
        for ident, record in state.items():
            self._items[ident] = scene_from_record(ident, record)
