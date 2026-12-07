"""Indexed in-memory repository of backup jobs with aggregate counters."""

from domain import clone_job


class Registry:
    """Insertion ordered identifier map exposing sorted views."""

    def __init__(self):
        self._jobs = {}
        self._order = []
        self.registers = 0
        self.removals = 0

    def has(self, job_id):
        """Membership probe used before duplicate sensitive writes."""
        return job_id in self._jobs

    def add(self, job):
        """Append a validated job, preserving registration order."""
        self._jobs[job["id"]] = job
        self._order.append(job["id"])
        self.registers += 1

    def get(self, job_id):
        """Lookup that returns None instead of raising."""
        return self._jobs.get(job_id)

    def remove(self, job_id):
        """Detach a job and return the evicted record."""
        job = self._jobs.pop(job_id)
        self._order.remove(job_id)
        self.removals += 1
        return job

    def ids(self):
        """Canonical ascending identifier list."""
        return sorted(self._jobs.keys())

    def size(self):
        return len(self._jobs)

    def jobs(self):
        """All live jobs in ascending id order."""
        return [self._jobs[ident] for ident in self.ids()]

    def count_status(self):
        """Bucket counts for the three lifecycle states."""
        counts = {state: 0 for state in ("READY", "DEGRADED", "SUSPENDED")}
        for job in self._jobs.values():
            counts[job["status"]] += 1
        return counts

    def snapshot(self):
        """Pre-image copy used by the journal before any mutation."""
        return [clone_job(self._jobs[ident]) for ident in self._order]

    def restore(self, rows):
        """Replace live state with a previously recorded snapshot."""
        self._jobs = {}
        self._order = []
        for row in rows:
            self._jobs[row["id"]] = clone_job(row)
            self._order.append(row["id"])
