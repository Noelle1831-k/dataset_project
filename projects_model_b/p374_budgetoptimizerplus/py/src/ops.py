"""Stateful budget operations and threshold policy."""
from domain import build_user, validate_budget, validate_register, validate_rollback, validate_spend
from lexer import LexError


def envelope_state(spent, limit):
    """Classify utilization without floating-point division or zero hazards."""
    if spent > limit:
        return "OVER"
    if limit > 0 and spent * 10_000 >= limit * 9_000:
        return "WARN"
    return "OK"


class OperationEngine:
    """Applies validated mutations while coordinating registry and journal."""

    def __init__(self, registry, journal):
        self.registry = registry
        self.journal = journal

    def register(self, pairs):
        user = build_user(pairs)
        self.registry.add(user)
        return "OK REGISTER id={} name={}".format(user["id"], user["name"])

    def budget(self, pairs):
        uid, cat, limit = validate_budget(pairs)
        user = self.registry.get(uid)
        self.journal.push(uid, self.registry.snapshot(uid))
        user["budgets"][cat] = limit
        return "OK BUDGET id={} category={} limit={}".format(uid, cat, limit)

    def spend(self, pairs):
        uid, cat, amount = validate_spend(pairs)
        user = self.registry.get(uid)
        if cat not in user["budgets"]:
            raise LexError("NO_BUDGET")
        self.journal.push(uid, self.registry.snapshot(uid))
        spent = user["spends"].get(cat, 0) + amount
        user["spends"][cat] = spent
        limit = user["budgets"][cat]
        return "OK SPEND id={} category={} spent={} limit={} state={}".format(
            uid, cat, spent, limit, envelope_state(spent, limit))

    def rollback(self, pairs):
        uid, steps = validate_rollback(pairs)
        self.registry.get(uid)
        snapshot, remaining = self.journal.rollback(uid, steps)
        self.registry.restore(uid, snapshot)
        total = self.registry.total_spent(snapshot)
        return "OK ROLLBACK id={} steps={} spent={} remaining={}".format(
            uid, steps, total, remaining)
