"""Append-only mutation history and snapshot rollback."""


class JournalLog:
    """A stack of pre-mutation snapshots with monotonic serial numbers."""

    def __init__(self):
        self.entries = []
        self.serial = 0

    def record(self, action, snapshot):
        """Push one successful mutation."""
        self.serial += 1
        self.entries.append({"seq": self.serial, "action": action, "snap": snapshot})

    def depth(self):
        """Current undo depth."""
        return len(self.entries)

    def rollback(self, registry):
        """Restore the newest snapshot, or return an EMPTY marker."""
        if not self.entries:
            return False, "ERR EMPTY"
        entry = self.entries.pop()
        registry.restore(entry["snap"])
        return True, "OK ROLLBACK seq={} action={}".format(entry["seq"], entry["action"])

    def actions(self):
        """Return action names for reporting and tests."""
        return [entry["action"] for entry in self.entries]
