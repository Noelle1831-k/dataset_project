"""Transaction history with exact pre-state snapshots and replay."""
MAX_JOURNAL = 1024


class JournalLog:
    """A chronological log used for photo-local rollback chains."""

    def __init__(self):
        self.entries = []

    def record(self, photo_id, snapshot):
        """Append a pre-mutation snapshot; None means the photo was absent."""
        if len(self.entries) >= MAX_JOURNAL:
            self.entries.pop(0)
        self.entries.append({"id": photo_id, "snapshot": snapshot})

    def pending(self, photo_id):
        """Count snapshots currently available for one photo."""
        return sum(1 for item in self.entries if item["id"] == photo_id)

    def rollback(self, photo_id, steps, registry):
        """Restore up to steps latest snapshots and return (applied, remaining)."""
        applied = 0
        while applied < steps:
            index = None
            for cursor in range(len(self.entries) - 1, -1, -1):
                if self.entries[cursor]["id"] == photo_id:
                    index = cursor
                    break
            if index is None:
                break
            snapshot = self.entries[index]["snapshot"]
            del self.entries[index]
            if snapshot is None:
                registry.remove(photo_id)
            else:
                registry.put(snapshot.clone())
            applied += 1
        return applied, self.pending(photo_id)

    def depth(self):
        """Return total retained transaction records."""
        return len(self.entries)
