"""Transaction history log with snapshot recording and reverse replay."""


class JournalLog:
    """Append-only journal of pre-mutation snapshots used for rollback."""

    def __init__(self):
        self.entries = []

    def size(self):
        return len(self.entries)

    def record(self, kind, name, before, income, income_entries):
        """Store the state that existed before the mutation is applied."""
        self.entries.append(
            {
                "kind": kind,
                "name": name,
                "before": before,
                "income": income,
                "income_entries": income_entries,
            }
        )

    def peek(self, back=1):
        if back < 1 or back > len(self.entries):
            return None
        return self.entries[-back]

    def rollback(self, steps, repo):
        """Replay the last ``steps`` entries in reverse and drop them."""
        income = 0
        income_entries = 0
        for _ in range(steps):
            entry = self.entries.pop()
            income = entry["income"]
            income_entries = entry["income_entries"]
            if entry["before"] is None:
                repo.drop(entry["name"])
            else:
                repo.restore(entry["before"])
        return income, income_entries

    def kinds(self):
        return [entry["kind"] for entry in self.entries]
