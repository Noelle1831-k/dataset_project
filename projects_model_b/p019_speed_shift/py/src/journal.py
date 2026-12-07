"""Transaction journal with snapshot recording and reverse replay."""


def snapshot_entrants(entrants):
    """Copy every entrant row so later mutations cannot leak into history."""
    frozen = {}
    for car_id in entrants:
        frozen[car_id] = dict(entrants[car_id])
    return frozen


class Journal:
    """Append-only log of race mutations that supports undo."""

    def __init__(self):
        self.entries = []

    def record(self, race_id, car_id, tick, entrants):
        """Store the pre-mutation image of one race."""
        entry = {
            "race": race_id,
            "car": car_id,
            "tick": tick,
            "entrants": snapshot_entrants(entrants),
        }
        self.entries.append(entry)
        return entry

    def depth(self):
        """How many mutations are still undoable."""
        return len(self.entries)

    def peek(self, race_id):
        """Most recent entry for a race, without removing it."""
        index = len(self.entries) - 1
        while index >= 0:
            entry = self.entries[index]
            if entry["race"] == race_id:
                return entry
            index -= 1
        return None

    def rewind(self, race_id):
        """Remove and return the newest entry belonging to a race."""
        index = len(self.entries) - 1
        while index >= 0:
            if self.entries[index]["race"] == race_id:
                entry = self.entries[index]
                del self.entries[index]
                return entry
            index -= 1
        return None

    def trim(self, race_id, keep):
        """Drop history beyond a depth bound for long churn runs."""
        excess = 0
        for entry in self.entries:
            if entry["race"] == race_id:
                excess += 1
        while excess > keep:
            for index in range(len(self.entries)):
                if self.entries[index]["race"] == race_id:
                    del self.entries[index]
                    excess -= 1
                    break
