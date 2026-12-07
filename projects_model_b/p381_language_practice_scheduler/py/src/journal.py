"""Transaction journal with snapshot recording and rollback replay."""
from domain import DomainError


class JournalLog:
    """Append-only mutation history supporting bounded undo."""

    def __init__(self):
        self._entries = []

    def record_register(self, sid):
        """Journal a creation; undo deletes the entity again."""
        self._entries.append({"kind": "register", "sid": sid, "snapshot": None})

    def record_log(self, snapshot):
        """Journal a practice log; undo restores the pre-log snapshot."""
        self._entries.append({"kind": "log", "sid": snapshot.sid,
                              "snapshot": snapshot})

    def record_remove(self, snapshot):
        """Journal a deletion; undo reinserts the snapshot."""
        self._entries.append({"kind": "remove", "sid": snapshot.sid,
                              "snapshot": snapshot})

    def size(self):
        return len(self._entries)

    def undo(self, registry, steps):
        """Replay the journal backwards for exactly `steps` entries."""
        if not self._entries:
            raise DomainError("EMPTY")
        if steps < 0 or steps > len(self._entries):
            raise DomainError("RANGE")
        undone = 0
        while undone < steps:
            entry = self._entries.pop()
            kind = entry["kind"]
            if kind == "register":
                if registry.get(entry["sid"]) is not None:
                    registry.remove(entry["sid"])
            elif kind == "log":
                registry.restore(entry["snapshot"])
            elif kind == "remove":
                registry.restore(entry["snapshot"])
            undone = undone + 1
        return undone
