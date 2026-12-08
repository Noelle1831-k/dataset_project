"""Indexed in-memory repository for drift run entities."""
from domain import Run


class Repository:
    """Stores one run per driver and offers snapshot/restore support."""

    def __init__(self):
        self.runs = {}

    def contains(self, driver):
        """Check whether a driver currently owns a run."""
        return driver in self.runs

    def fetch(self, driver):
        """Look up a run, returning None when absent."""
        return self.runs.get(driver)

    def put(self, run):
        """Insert or replace a run under its driver key."""
        self.runs[run.driver] = run

    def drop(self, driver):
        """Remove a run and return it, or return None."""
        return self.runs.pop(driver, None)

    def all_runs(self):
        """Return the live records in deterministic driver order."""
        return [self.runs[key] for key in sorted(self.runs)]

    def count(self):
        """Number of indexed runs."""
        return len(self.runs)

    def snapshot(self):
        """Deep-enough copy of every run for the journal."""
        return [self.runs[key].as_dict() for key in sorted(self.runs)]

    def restore(self, records):
        """Replace the registry contents from a recorded snapshot."""
        self.runs = {}
        for record in records:
            run = Run.from_dict(record)
            self.runs[run.driver] = run
