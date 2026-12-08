"""Indexed plan repository with deterministic enumeration and counters."""
from domain import STATUS_COMPLETE, plan_status


class Registry:
    """Owns plan records; all mutations happen through explicit methods."""

    def __init__(self):
        self._plans = {}

    def add(self, plan):
        """Insert a new plan; callers check duplicates before this call."""
        self._plans[plan.pid] = plan

    def get(self, pid):
        """Return a plan or None without leaking dictionary internals."""
        return self._plans.get(pid)

    def contains(self, pid):
        return pid in self._plans

    def size(self):
        return len(self._plans)

    def ordered(self):
        """Return all plans in canonical ID order."""
        return [self._plans[pid] for pid in sorted(self._plans)]

    def completed_count(self):
        return sum(1 for plan in self._plans.values() if plan_status(plan) == STATUS_COMPLETE)

    def total_spent(self):
        return sum(plan.spent for plan in self._plans.values())
