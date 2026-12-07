"""Mutation journal: structured history stack and inverse replay."""

from domain import Experience


class JournalLog:
    """Append-only history of reversible catalog mutations."""

    def __init__(self):
        self._entries = []
        self.recorded = 0

    def record(self, kind, ident, payload=None):
        """Store one structured mutation record for later replay."""
        self._entries.append({"kind": kind, "ident": ident, "payload": payload})
        self.recorded += 1

    def depth(self):
        """Number of mutations still available for rollback."""
        return len(self._entries)

    def undo(self, repo, count):
        """Revert the newest `count` records; return -1 when history is too short."""
        if count < 1 or count > len(self._entries):
            return -1
        done = 0
        while done < count:
            entry = self._entries.pop()
            self._revert(repo, entry)
            done += 1
        return done

    def _revert(self, repo, entry):
        """Apply the inverse of a single mutation record."""
        kind = entry["kind"]
        ident = entry["ident"]
        payload = entry["payload"]
        if kind == "REGISTER":
            repo.remove(ident)
        elif kind == "REMOVE":
            repo.add(Experience(*payload))
        elif kind == "UPDATE":
            exp = repo.get(ident)
            if exp is not None:
                (exp.cost, exp.slots, exp.status, exp.duration) = payload
        elif kind == "BOOK":
            exp = repo.get(ident)
            if exp is not None:
                exp.slots += payload["guests"]
                exp.revenue -= payload["total"]
                exp.bookings -= 1
        elif kind == "REVIEW":
            exp = repo.get(ident)
            if exp is not None:
                exp.rating_sum -= payload
                exp.rating_count -= 1
