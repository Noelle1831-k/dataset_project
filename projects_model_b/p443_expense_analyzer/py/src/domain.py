"""Domain entities, budget status constants and invariant helpers."""

from dataclasses import dataclass


class Status:
    """Canonical budget comparison labels."""

    UNDER = "UNDER"
    EXACT = "EXACT"
    OVER = "OVER"
    UNBUDGETED = "UNBUDGETED"


@dataclass(frozen=True)
class Expense:
    """An immutable registered spend entry."""

    ident: str
    category: str
    amount: int


@dataclass(frozen=True)
class Budget:
    """A category spending ceiling in cents."""

    category: str
    limit: int


@dataclass(frozen=True)
class CategoryRow:
    """A joined spend/budget projection used by reports."""

    category: str
    spend: int
    limit: int
    remaining: int
    status: str


def build_expense(ident, category, amount):
    """Build and validate a ledger entity."""
    if ident == "" or category == "" or amount < 0:
        raise ValueError("invalid expense")
    return Expense(ident, category, amount)


def build_budget(category, limit):
    """Build and validate a budget entity."""
    if category == "" or limit < 0:
        raise ValueError("invalid budget")
    return Budget(category, limit)


def classify(spend, limit):
    """Compare non-negative spend with an optional limit of -1."""
    if limit < 0:
        return Status.UNBUDGETED
    if spend < limit:
        return Status.UNDER
    if spend == limit:
        return Status.EXACT
    return Status.OVER


def project_row(category, spend, limit):
    """Join spend and a possibly absent budget into a report row."""
    status = classify(spend, limit)
    remaining = 0 if limit < 0 else limit - spend
    return CategoryRow(category, spend, limit, remaining, status)


def overrun(spend, limit):
    """Return the positive over-budget amount, or zero."""
    if limit >= 0 and spend > limit:
        return spend - limit
    return 0
