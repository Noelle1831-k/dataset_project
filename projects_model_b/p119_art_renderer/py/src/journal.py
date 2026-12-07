"""Undo journal: per-command inverse records for deterministic rollback."""
import domain


class JournalLog:
    """Stack of inverse operations; each mutating command pushes one entry."""

    def __init__(self):
        self.entries = []

    def depth(self):
        return len(self.entries)

    def record(self, kind, layer_id, prev):
        self.entries.append({"kind": kind, "id": layer_id, "prev": prev})

    def rollback(self, registry, steps):
        """Undo `steps` entries; None when the request exceeds the stack."""
        if steps < 1 or steps > len(self.entries):
            return None
        undone = 0
        while undone < steps:
            entry = self.entries.pop()
            self._invert(registry, entry)
            undone += 1
        return undone

    def _invert(self, registry, entry):
        if entry["kind"] == "CREATE":
            registry.drop(entry["id"])
            return
        layer = registry.find(entry["id"])
        if layer is None:
            return
        if entry["kind"] == "REMOVE":
            layer.status = domain.STATUS_LIVE
        else:
            layer.restore(entry["prev"])
