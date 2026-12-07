"""Transaction history log with snapshot recording and replay support."""


class JournalLog:
    """Append-only pre-image log consumed in strict LIFO order."""

    def __init__(self):
        self.entries = []

    def record(self, operation, asset_id, before):
        """Store one mutation and its prior asset state."""
        self.entries.append({
            "operation": operation,
            "asset_id": asset_id,
            "before": before,
        })

    def pop(self):
        """Remove and return the newest mutation event."""
        return self.entries.pop()

    def size(self):
        """Return the number of replayable mutations."""
        return len(self.entries)

    def is_empty(self):
        """Report whether there is no rollback history."""
        return len(self.entries) == 0

    def last_operation(self):
        """Expose the newest operation name without removing the entry."""
        if not self.entries:
            return None
        return self.entries[-1]["operation"]

    def operation_counts(self):
        """Aggregate history by operation name for audit displays."""
        counts = {}
        for entry in self.entries:
            operation = entry["operation"]
            counts[operation] = counts.get(operation, 0) + 1
        return counts
