"""Indexed skill repository with lookup and aggregate helpers."""

from domain import Skill, clone_skill


class SkillRegistry:
    """Dictionary-backed store; snapshots are independent copies."""

    def __init__(self):
        self._items = {}

    def count(self):
        """Number of registered skills."""
        return len(self._items)

    def exists(self, skill_id):
        """Fast membership check used before mutations."""
        return skill_id in self._items

    def add(self, skill):
        """Insert a fully validated skill record."""
        self._items[skill.skill] = clone_skill(skill)

    def get(self, skill_id):
        """Look up one record, returning None when absent."""
        found = self._items.get(skill_id)
        return clone_skill(found) if found is not None else None

    def put(self, skill):
        """Replace an existing record with a validated copy."""
        self._items[skill.skill] = clone_skill(skill)

    def remove(self, skill_id):
        """Delete a record and return whether it existed."""
        if skill_id not in self._items:
            return False
        del self._items[skill_id]
        return True

    def all_items(self):
        """Return independent copies for query and reporting passes."""
        return [clone_skill(item) for item in self._items.values()]

    def status_counts(self):
        """Aggregate current entries by readiness band."""
        counts = {"READY": 0, "TRAINING": 0, "BLOCKED": 0}
        for item in self._items.values():
            counts[item.status()] += 1
        return counts

    def snapshot(self):
        """Capture a deep-enough copy suitable for rollback replay."""
        return {key: clone_skill(value) for key, value in self._items.items()}

    def restore(self, state):
        """Replace all contents from a journal snapshot."""
        self._items = {key: clone_skill(value) for key, value in state.items()}
