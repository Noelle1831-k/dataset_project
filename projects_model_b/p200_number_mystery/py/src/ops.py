"""Stateful puzzle operations, mutation policy and rollback orchestration."""

from domain import LEVEL_MAX, LEVEL_MIN, VALUE_MAX, VALUE_MIN, apply_rule, normalize_mode
from journal import JournalLog
from registry import Registry


class OperationEngine:
    """Owns the active puzzle state and its transaction history."""

    def __init__(self):
        self.registry = Registry()
        self.journal = JournalLog()
        self.initialized = False
        self.level = 0
        self.mode = "asc"
        self.target = 0
        self.passes = 0
        self.revision = 0

    def init(self, level, mode):
        """Start a fresh run after validating the difficulty policy."""
        canonical = normalize_mode(mode)
        if canonical is None or level < LEVEL_MIN or level > LEVEL_MAX:
            return {"ok": False, "code": "BOUNDS"}
        self.registry.clear()
        self.journal.clear()
        self.initialized = True
        self.level = level
        self.mode = canonical
        self.target = 300 + 100 * level
        self.passes = 0
        self.revision = 1
        return {
            "ok": True,
            "level": level,
            "mode": canonical,
            "target": self.target,
        }

    def _record(self, action):
        """Take a snapshot before a mutation and remember its label."""
        self.journal.push(
            {
                "repo": self.registry.snapshot(),
                "passes": self.passes,
            },
            action,
        )

    def add(self, value):
        """Create one clue, rejecting empty/foreign states and capacity."""
        if not self.initialized:
            return {"ok": False, "code": "STATE"}
        if value < VALUE_MIN or value > VALUE_MAX:
            return {"ok": False, "code": "BOUNDS"}
        self._record("ADD")
        entity = self.registry.add(value)
        if entity is None:
            self.journal.pop()
            return {"ok": False, "code": "FULL"}
        self.revision += 1
        return {
            "ok": True,
            "id": entity.ident,
            "value": entity.value,
            "count": self.registry.count(),
        }

    def step(self, passes):
        """Apply the rule to all clues and evaluate the target condition."""
        if not self.initialized:
            return {"ok": False, "code": "STATE"}
        if self.registry.count() == 0:
            return {"ok": False, "code": "EMPTY"}
        self._record("STEP")
        for entry in self.registry.items:
            entry.value = apply_rule(entry.value, self.level, self.mode)
        self.passes += passes
        self.revision += 1
        matched = self.registry.value_count(self.target)
        return {
            "ok": True,
            "n": passes,
            "passes": self.passes,
            "count": self.registry.count(),
            "match": matched,
            "sum": self.registry.total(),
        }

    def undo(self, passes):
        """Restore committed snapshots newest-first."""
        if not self.initialized:
            return {"ok": False, "code": "STATE"}
        if self.journal.count() == 0:
            return {"ok": False, "code": "EMPTY"}
        actual = 0
        while actual < passes:
            snapshot = self.journal.pop()
            if snapshot is None:
                break
            self.registry.restore(snapshot["repo"])
            self.passes = snapshot["passes"]
            actual += 1
        self.revision += 1
        return {
            "ok": True,
            "n": actual,
            "count": self.registry.count(),
            "passes": self.passes,
            "revision": self.revision,
        }

    @staticmethod
    def alert_for(matched, count):
        """Policy: half or more matches make the puzzle hot."""
        return count > 0 and matched >= (count + 1) // 2
