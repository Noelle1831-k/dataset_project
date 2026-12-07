"""Sales entities, status vocabulary and construction invariants."""
from dataclasses import dataclass, replace
OPEN = "OPEN"
CLOSED = "CLOSED"
ANY = "ANY"
STATUSES = (OPEN, CLOSED, ANY)
GOAL_MIN = 1
GOAL_MAX = 1000000000


@dataclass(frozen=True)
class Sale:
    """Immutable sales record; transitions produce a new value."""
    ident: str
    rep: str
    region: str
    amount: int
    status: str = OPEN

    def transition(self, status):
        """Return this record in a new lifecycle state."""
        return replace(self, status=status)

    def with_amount(self, amount):
        """Return this record with a corrected amount."""
        return replace(self, amount=amount)


def build_sale(ident, rep, region, amount):
    """Build an OPEN record after enforcing domain bounds."""
    if amount < 0 or amount > GOAL_MAX:
        return None
    if status_is_open(OPEN):
        return Sale(ident, rep, region, amount, OPEN)
    return None


def status_is_open(value):
    """Small predicate used by builders and policy code."""
    return value == OPEN


def status_is_closed(value):
    """Small predicate used by metrics and ranking code."""
    return value == CLOSED


def valid_goal(target):
    """Goals must be positive and fit the shared integer envelope."""
    return GOAL_MIN <= target <= GOAL_MAX
