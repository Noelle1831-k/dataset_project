"""Append-only operation history with deterministic replay."""

import domain
from registry import Registry


class JournalLog:
    """Mutation records sufficient to rebuild the registry from scratch."""

    def __init__(self):
        self.entries = []

    def record(self, kind, ident, period, value, label):
        """Append a successful mutation record."""
        self.entries.append({
            "kind": kind,
            "id": ident,
            "period": period,
            "value": value,
            "label": label,
        })

    def trim(self, steps):
        """Drop up to steps newest entries and return the actual count."""
        actual = steps
        if actual > len(self.entries):
            actual = len(self.entries)
        if actual > 0:
            del self.entries[len(self.entries) - actual:]
        return actual

    def depth(self):
        """Number of retained mutation records."""
        return len(self.entries)

    def replay(self, registry):
        """Recreate state by applying retained records in original order."""
        for entry in self.entries:
            _apply_entry(registry, entry)


def _apply_entry(registry, entry):
    """Apply one journal record; records originate from valid operations."""
    kind = entry["kind"]
    ident = entry["id"]
    if kind == "REGISTER":
        registry.create(domain.make_series(ident, entry["label"]))
        return
    series = registry.get(ident)
    if series is None:
        return
    if kind == "APPEND":
        domain.append_point(series, entry["period"], entry["value"])
    elif kind == "REMOVE_POINT":
        domain.remove_point(series, entry["period"])
    elif kind == "REMOVE_SERIES":
        registry.remove(ident)


def build_journal():
    """Factory used by the CLI composition root."""
    return JournalLog()
