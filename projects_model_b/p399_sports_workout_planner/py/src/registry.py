"""Indexed in-memory repository for workout plans."""
from domain import Plan


class Registry:
    """Dictionary-backed plan repository with sport lookups."""

    def __init__(self):
        self._plans = {}

    def add(self, plan):
        """Insert a plan, returning False on a duplicate identifier."""
        if plan.plan_id in self._plans:
            return False
        self._plans[plan.plan_id] = plan
        return True

    def get(self, plan_id):
        """Look up one plan by canonical identifier."""
        return self._plans.get(plan_id)

    def remove(self, plan_id):
        """Remove and return one plan, or None when absent."""
        plan = self._plans.get(plan_id)
        if plan is None:
            return None
        del self._plans[plan_id]
        return plan

    def all_plans(self):
        """Return plans in deterministic insertion order."""
        return list(self._plans.values())

    def by_sport(self, sport):
        """Return only plans whose sport token matches."""
        return [plan for plan in self._plans.values() if plan.sport == sport]

    def count(self):
        """Return the number of stored plans."""
        return len(self._plans)

    def clear(self):
        """Drop every plan, used by defensive initialization."""
        self._plans = {}


def describe_registry(registry):
    """Small diagnostic summary used by tests and callers."""
    sports = {}
    for plan in registry.all_plans():
        sports[plan.sport] = sports.get(plan.sport, 0) + 1
    return {"plans": registry.count(), "sports": sports}
