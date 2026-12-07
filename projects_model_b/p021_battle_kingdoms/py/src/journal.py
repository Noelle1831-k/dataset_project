"""Transaction history log, snapshot capture and rollback replay."""
from lexer import ArgError


class JournalLog:
    """Append-only log of pre-command registry snapshots."""

    def __init__(self):
        self.entries = []

    def depth(self):
        """Return the number of replayable transactions."""
        return len(self.entries)

    def capture(self, label, registry):
        """Record the state *before* a mutating command executes."""
        self.entries.append({"label": label, "state": registry.snapshot()})
        return len(self.entries)

    def describe(self, index):
        """Return a compact label for a log position, or an empty string."""
        if index < 0 or index >= len(self.entries):
            return ""
        entry = self.entries[index]
        return "{0}@{1}".format(entry["label"], entry["state"]["tick"])

    def rollback(self, steps, registry):
        """Replay back `steps` transactions and rewind the tick clock."""
        if steps < 1 or steps > len(self.entries):
            raise ArgError("JOURNAL")
        entry = self.entries[-steps]
        registry.restore(entry["state"])
        del self.entries[-steps:]
        return steps

    def labels(self):
        """Return the ordered list of transaction labels for diagnostics."""
        return [entry["label"] for entry in self.entries]

    def last_label(self):
        """Return the most recent transaction label, or None when empty."""
        if not self.entries:
            return None
        return self.entries[-1]["label"]
