"""Snapshot journal and reverse replay used by the rollback command."""
from domain import Threat


class JournalLog:
    """Bounded transaction history; records the state preceding each mutation."""

    def __init__(self):
        self._entries = []

    def push(self, operation, ident, before):
        """Append an immutable-enough snapshot for a successful mutation."""
        self._entries.append({
            "operation": operation,
            "id": ident,
            "before": None if before is None else before.clone(),
        })

    def depth(self):
        """Number of currently reversible mutations."""
        return len(self._entries)

    def rollback(self, repo, requested):
        """Reverse up to requested entries and return the applied count."""
        applied = min(requested, len(self._entries))
        for _ in range(applied):
            entry = self._entries.pop()
            before = entry["before"]
            if before is None:
                repo.remove(entry["id"])
            else:
                repo.replace(Threat(before.id, before.zone, before.risk,
                                    before.threats, before.scans,
                                    before.quarantined))
        return applied

    def operations(self):
        """Read-only description list useful for diagnostics and audits."""
        return [entry["operation"] for entry in self._entries]
