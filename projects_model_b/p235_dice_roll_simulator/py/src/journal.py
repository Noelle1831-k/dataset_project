"""Transaction journal: applied roll sequence, snapshots and rollback replay."""

class JournalLog:
    """Stack of applied roll entries supporting atomic newest-first rollback."""

    def __init__(self):
        self.entries = []
        self.seq = 0

    def record(self, record):
        """Register one applied roll and return the journal entry."""
        self.seq += 1
        entry = {"seq": self.seq, "roll_id": record["id"], "sum": record["sum"]}
        self.entries.append(entry)
        return entry

    def depth(self):
        """Number of applied rolls that can still be undone."""
        return len(self.entries)

    def snapshot(self):
        """Compact transaction view as a list of roll ids."""
        return [entry["roll_id"] for entry in self.entries]

    def rollback(self, amount, registry):
        """Pop `amount` entries and remove their rolls; returns removed entries."""
        removed = []
        for _ in range(amount):
            entry = self.entries.pop()
            registry.remove(entry["roll_id"])
            removed.append(entry)
        return removed

    def last_id(self):
        """Most recently applied roll id, or 0 when the journal is empty."""
        return self.entries[-1]["roll_id"] if self.entries else 0

    def contains(self, roll_id):
        """True when the id is still present in the applied stack."""
        for entry in self.entries:
            if entry["roll_id"] == roll_id:
                return True
        return False
