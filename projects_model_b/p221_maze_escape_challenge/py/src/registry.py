"""Indexed expedition repository and aggregate status counters."""

from domain import ACTIVE, ESCAPED, EXHAUSTED, make_run


class RunRegistry:
    """Insertion-ordered repository of expedition runs keyed by numeric id."""

    def __init__(self):
        self._runs = {}
        self._next_id = 1

    def create(self, level, budget):
        """Allocate the next run id and store a fresh run."""
        run = make_run(self._next_id, level, budget)
        self._runs[run.run_id] = run
        self._next_id += 1
        return run

    def get(self, run_id):
        """Look up a run, returning None when absent."""
        return self._runs.get(run_id)

    def require(self, run_id):
        """Look up a run while preserving a stable error contract."""
        run = self.get(run_id)
        if run is None:
            raise KeyError(run_id)
        return run

    def all_runs(self):
        """Return runs in ascending numeric id order."""
        return [self._runs[key] for key in sorted(self._runs)]

    def count(self):
        """Count indexed runs."""
        return len(self._runs)

    def status_counts(self):
        """Aggregate the three terminal/active lifecycle counters."""
        counters = {ACTIVE: 0, ESCAPED: 0, EXHAUSTED: 0}
        for run in self._runs.values():
            counters[run.status] += 1
        return counters

    def lookup_many(self, run_ids):
        """Resolve an id sequence while skipping absent entries."""
        found = []
        for run_id in run_ids:
            run = self.get(run_id)
            if run is not None:
                found.append(run)
        return found
