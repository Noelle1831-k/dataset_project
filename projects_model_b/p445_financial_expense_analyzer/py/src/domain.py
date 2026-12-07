"""Expense entities, budget records and deterministic policy constants."""

from dataclasses import dataclass

AMOUNT_MAX = 1000000000
DAY_MIN = 1
DAY_MAX = 366
LIMIT_MAX = 1000000000
BPS = 10000
WATCH_BPS = 9000


@dataclass
class Expense:
    """A registered expense under an immutable category."""
    ident: str
    category: str
    amount: int
    day: int


@dataclass
class Budget:
    """A category spending ceiling denominated in integer cents."""
    category: str
    limit_cents: int


@dataclass
class Snapshot:
    """The inverse information required to undo one mutation."""
    action: str
    ident: str = ""
    category: str = ""
    amount: int = 0
    day: int = 0
    had_budget: bool = False
    limit_cents: int = 0


def build_expense(ident, category, amount, day):
    """Build an expense after validating its integer envelope."""
    if amount < 0 or amount > AMOUNT_MAX:
        raise ValueError("amount")
    if day < DAY_MIN or day > DAY_MAX:
        raise ValueError("day")
    return Expense(ident, category, amount, day)


def classify_spend(spent, limit_cents):
    """Return (status, used_bps) using threshold-first integer policy."""
    if limit_cents is None:
        return "UNBUDGETED", 0
    if limit_cents == 0:
        used = 0 if spent == 0 else BPS
    else:
        used = (spent * BPS) // limit_cents
    if spent > limit_cents:
        return "OVER", used
    if used >= WATCH_BPS:
        return "WATCH", used
    return "OK", used
