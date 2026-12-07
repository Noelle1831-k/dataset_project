"""Indexed plan repository and state snapshot helpers."""

from copy import deepcopy

from domain import Plan


class Repository:
    """Dictionary-backed store with deterministic id-order access."""

    def __init__(self):
        self.plans = {}
        self.next_seq = 1

    def add(self, plan):
        if plan.id in self.plans:
            return False
        self.plans[plan.id] = plan
        return True

    def get(self, plan_id):
        return self.plans.get(plan_id)

    def remove(self, plan_id):
        return self.plans.pop(plan_id, None) is not None

    def all_plans(self):
        return sorted(self.plans.values(), key=lambda plan: plan.id)

    def count(self):
        return len(self.plans)

    def record_count(self):
        return sum(len(plan.records) for plan in self.plans.values())

    def take_sequence(self):
        seq = self.next_seq
        self.next_seq += 1
        return seq

    def snapshot(self):
        return {"plans": deepcopy(self.plans), "next_seq": self.next_seq}

    def restore(self, state):
        self.plans = deepcopy(state["plans"])
        self.next_seq = state["next_seq"]


def get_or_none(repository, plan_id):
    """Lookup helper returning a plan without raising for absent ids."""
    plan = repository.get(plan_id)
    return plan if isinstance(plan, Plan) else None
