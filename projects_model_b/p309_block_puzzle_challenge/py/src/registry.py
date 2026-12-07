"""Indexed run repository and active-session bookkeeping."""

from domain import ACTIVE, ABANDONED, make_run


class Registry:
    """Stores runs by id and points at the one currently being played."""

    def __init__(self):
        self.runs = {}
        self.active_id = None
        self.next_id = 1

    def create(self, level, target):
        """Allocate an id, build the run, and make it active."""
        run = make_run(self.next_id, level, target)
        self.runs[run.run_id] = run
        self.active_id = run.run_id
        self.next_id += 1
        return run

    def get(self, run_id):
        """Look up a run, returning None when absent."""
        return self.runs.get(run_id)

    def active(self):
        """Return the active run or None."""
        if self.active_id is None:
            return None
        return self.runs.get(self.active_id)

    def abandon_active(self):
        """Close an unfinished prior run before a fresh INIT."""
        run = self.active()
        if run is not None and run.status == ACTIVE:
            run.status = ABANDONED
            return run.run_id
        return None

    def ordered(self):
        """Return all runs in ascending id order for stable scans."""
        return [self.runs[key] for key in sorted(self.runs)]

    def total(self):
        """Count every run retained by the session."""
        return len(self.runs)

    def status_count(self, status):
        """Count runs in a particular lifecycle state."""
        total = 0
        for run in self.runs.values():
            if run.status == status:
                total += 1
        return total
