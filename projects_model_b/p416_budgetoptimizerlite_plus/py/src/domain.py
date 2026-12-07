"""Budget entities, invariants, and status classification."""

from dataclasses import dataclass, field

KIND_EXPENSE = "expense"
KIND_INCOME = "income"
KINDS = (KIND_EXPENSE, KIND_INCOME)
WARNING_BP = 8000


@dataclass
class Transaction:
    """One immutable-ish income or expense entry in a plan."""

    kind: str
    category: str
    amount: int


@dataclass
class Plan:
    """Budget plan with a base income, savings goal, and ledger entries."""

    id: str
    income: int
    goal: int
    records: list = field(default_factory=list)


def build_plan(plan_id, income, goal):
    """Construct a plan after enforcing non-negative money invariants."""
    if income < 0 or goal < 0:
        raise ValueError("negative money")
    return Plan(plan_id, income, goal, [])


def build_transaction(kind, category, amount):
    """Construct a transaction, rejecting unknown kinds and zero amounts."""
    if kind not in KINDS or amount <= 0:
        raise ValueError("transaction invariant")
    return Transaction(kind, category, amount)


def savings_credit(remaining, goal):
    """Return the portion of positive remaining budget credited to savings."""
    available = max(remaining, 0)
    return min(available, goal) if goal > 0 else available


def classify_status(income, expenses, goal, credit):
    """Classify a plan with deterministic threshold comparisons."""
    if expenses > income:
        return "over"
    if income == 0 and expenses == 0:
        return "empty"
    if goal > 0 and credit >= goal:
        return "goal_met"
    if income > 0 and expenses * 10000 // income >= WARNING_BP:
        return "warning"
    return "ok"
