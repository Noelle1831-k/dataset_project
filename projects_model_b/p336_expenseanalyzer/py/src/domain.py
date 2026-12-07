"""Expense records, constants, and pure invariant checks."""

from dataclasses import dataclass

STATUS_UNSET = "UNSET"
STATUS_UNDER = "UNDER"
STATUS_EXACT = "EXACT"
STATUS_OVER = "OVER"

ESSENTIAL = 1
OPTIONAL = 0


@dataclass(frozen=True)
class Expense:
    """An immutable expense record identified by its stable id."""

    record_id: str
    category: str
    amount: int
    essential: int


def build_expense(record_id, category, amount, essential):
    """Construct a record after validating the essential flag domain."""
    if essential != ESSENTIAL and essential != OPTIONAL:
        raise ValueError("essential flag")
    return Expense(record_id, category, amount, int(essential))


def clone_expense(expense):
    """Copy a record so snapshots never alias live registry objects."""
    return Expense(expense.record_id, expense.category, expense.amount, expense.essential)


def budget_status(total, budget):
    """Classify spend against a budget using exact integer comparisons."""
    if budget <= 0:
        return STATUS_UNSET
    if total > budget:
        return STATUS_OVER
    if total == budget:
        return STATUS_EXACT
    return STATUS_UNDER


def is_valid_essential(flag):
    """Return whether a flag denotes essential or optional spending."""
    return flag == ESSENTIAL or flag == OPTIONAL
