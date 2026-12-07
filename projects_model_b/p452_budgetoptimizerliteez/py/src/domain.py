"""Budget entities, invariant checks and canonical status thresholds."""
from dataclasses import dataclass

UNDER = "UNDER"
NEAR = "NEAR"
OVER = "OVER"
UNDER_CEIL = 8000
NEAR_CEIL = 10000
OUTLIER_FLOOR = 15000


@dataclass
class Budget:
    """A single budget envelope with integer-cent balances."""

    id: str
    category: str
    limit: int
    spent: int = 0
    active: bool = True


def build_budget(ident, category, limit):
    """Build a zero-spend budget after validating the positive limit."""
    if limit <= 0:
        raise ValueError("limit")
    return Budget(ident, category, limit)


def usage_bp(budget):
    """Return floor usage in basis points without floating point."""
    return (budget.spent * 10000) // budget.limit


def status_for(bp):
    """Map a usage basis-point value onto the three budget states."""
    if bp < UNDER_CEIL:
        return UNDER
    if bp <= NEAR_CEIL:
        return NEAR
    return OVER


def classify(budget):
    """Return `(usage_bp, status)` for an entity snapshot."""
    bp = usage_bp(budget)
    return bp, status_for(bp)


def format_row(budget):
    """Render one canonical FILTER row."""
    bp, state = classify(budget)
    return (
        f"ROW id={budget.id} cat={budget.category} limit={budget.limit} "
        f"spent={budget.spent} usage_bp={bp} status={state}"
    )


def clone_budget(budget):
    """Copy an entity so journal snapshots remain immutable."""
    return Budget(budget.id, budget.category, budget.limit, budget.spent, budget.active)
