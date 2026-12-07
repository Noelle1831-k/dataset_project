"""Append-only transaction journal with inverse-replay rollback."""

from domain import Record


class JournalLog:
    """Stack of mutation entries; each entry carries the inverse snapshot."""

    def __init__(self):
        self.entries = []
        self.replays = 0

    def push(self, kind, rid, before=None, after=None):
        """Record one successful mutation."""
        self.entries.append({
            "kind": kind,
            "rid": rid,
            "before": before.clone() if before is not None else None,
            "after": after.clone() if after is not None else None,
        })

    def depth(self):
        """Number of un-rolled-back mutations."""
        return len(self.entries)

    def _invert(self, registry, entry):
        """Apply the compensating action for a single entry."""
        kind = entry["kind"]
        if kind == "REGISTER":
            return registry.remove(entry["rid"]) is not None
        if kind == "UPDATE":
            snapshot = entry["before"]
            return False if snapshot is None else registry.replace(snapshot.clone())
        if kind == "REMOVE":
            snapshot = entry["before"]
            return False if snapshot is None else registry.add(snapshot.clone())
        return False

    def rollback(self, registry, limit):
        """Undo up to `limit` newest entries and return the applied count."""
        if limit <= 0 or not self.entries:
            return 0
        applied = 0
        while applied < limit and self.entries:
            entry = self.entries.pop()
            if self._invert(registry, entry):
                applied += 1
        self.replays += applied
        return applied

    def describe(self):
        """Compact diagnostic string used by INSPECT."""
        kinds = [entry["kind"] for entry in self.entries]
        return "%d:%s" % (len(kinds), ",".join(kinds[-3:]) if kinds else "-")
