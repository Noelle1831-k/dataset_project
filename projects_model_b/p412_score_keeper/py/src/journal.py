"""Update journal, immutable snapshots and LIFO rollback replay."""

from domain import MAX_JOURNAL


class JournalLog:
    """Bounded undo log containing one snapshot per successful update."""
    def __init__(self):
        self.entries = []

    def capacity_left(self):
        """Available transaction slots."""
        return MAX_JOURNAL - len(self.entries)

    def snapshot(self, team):
        """Capture the pre-update mutable fields of a team."""
        return {
            "team": team.team,
            "score": team.score,
            "ticks": team.ticks,
            "updates": team.updates,
        }

    def append(self, snapshot):
        """Commit one captured snapshot to the log."""
        if len(self.entries) >= MAX_JOURNAL:
            return False
        self.entries.append(snapshot)
        return True

    def history(self):
        """Current number of replayable transactions."""
        return len(self.entries)

    def rollback(self, repository, steps):
        """Restore the last `steps` snapshots; return a status and count."""
        if steps > len(self.entries):
            return "EMPTY", len(self.entries)
        for _ in range(steps):
            snapshot = self.entries.pop()
            repository.restore(snapshot)
        return "OK", steps
