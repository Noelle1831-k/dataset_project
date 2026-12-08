"""Indexed run repository and aggregate counters."""
from domain import new_run


class RunRegistry:
    """Owns the active run, finalized records, and level index."""

    def __init__(self):
        self._next_run = 1
        self._current = None
        self._records = []
        self._levels = {}
        self.starts = 0
        self.abandoned = 0
        self.clears = 0
        self.traps = 0

    def start(self, level, abandoned=False):
        """Index a level and begin a new monotonically numbered run."""
        self._levels[level.level_id] = level
        if abandoned and self._current is not None:
            self.abandoned += 1
        self.starts += 1
        self._current = new_run(level, self._next_run)
        self._next_run += 1
        return self._current

    def current(self):
        """Return the active or most recently finished run."""
        return self._current

    def level(self, level_id):
        """Look up a level by its external identifier."""
        return self._levels.get(level_id)

    def finalize(self, state, score):
        """Finalize a terminal run and record clears in the leaderboard."""
        if state.finalized:
            return
        state.finalized = True
        if state.status == "CLEARED":
            self._records.append({
                "run": state.run_id,
                "id": state.level.level_id,
                "score": score,
                "ticks": state.ticks,
                "moves": state.moves,
                "stars": len(state.collected),
            })
            self.clears += 1
        elif state.status == "TRAPPED":
            self.traps += 1

    def revoke(self, run_id):
        """Remove a clear record that an undo has invalidated."""
        before = len(self._records)
        self._records = [row for row in self._records if row["run"] != run_id]
        if len(self._records) < before:
            self.clears = max(0, self.clears - 1)

    def records(self):
        """Return a shallow copy of finalized clear records."""
        return list(self._records)

    def record_count(self):
        """Count leaderboard-eligible runs."""
        return len(self._records)
