"""Core profit-margin entities, invariants, and deterministic formatting."""

from dataclasses import dataclass

MARGIN_SCALE = 10000
MAX_ID_LEN = 32
MAX_AMOUNT = 100000000
MAX_ENTITIES = 2048
STRONG_BPS = 3000
SOLID_BPS = 2000
FAIR_BPS = 1000


def trunc_div(numerator, denominator):
    """Divide signed integers by truncating toward zero (never floor)."""
    if denominator == 0:
        return 0
    negative = (numerator < 0) != (denominator < 0)
    quotient = abs(numerator) // abs(denominator)
    return -quotient if negative else quotient


def margin_bps(revenue, cost):
    """Return profit as basis points of revenue, truncated to an integer."""
    if revenue <= 0:
        return 0
    return trunc_div((revenue - cost) * MARGIN_SCALE, revenue)


def format_pct(bps):
    """Render basis points as a fixed two-decimal signed percentage."""
    sign = "-" if bps < 0 else ""
    value = abs(bps)
    return "%s%d.%02d" % (sign, value // 100, value % 100)


def valid_id(value):
    """Check the compact entity-id alphabet and length."""
    if value is None or not (1 <= len(value) <= MAX_ID_LEN):
        return False
    return all(ch.isalnum() or ch in "_-" for ch in value)


def grade_for(profit, bps):
    """Map profitability and margin into a stable A/B/C/D/L grade."""
    if profit < 0:
        return "L"
    if bps >= STRONG_BPS:
        return "A"
    if bps >= SOLID_BPS:
        return "B"
    if bps >= FAIR_BPS:
        return "C"
    return "D"


def alert_for(profit, bps):
    """Classify threshold bands used by mutation responses."""
    if profit < 0:
        return "LOSS"
    if bps < FAIR_BPS:
        return "THIN"
    if bps < SOLID_BPS:
        return "FAIR"
    if bps < STRONG_BPS:
        return "SOLID"
    return "STRONG"


@dataclass(frozen=True)
class Entity:
    """Immutable product/service revenue record."""

    id: str
    revenue: int
    cost: int

    @property
    def profit(self):
        return self.revenue - self.cost

    @property
    def bps(self):
        return margin_bps(self.revenue, self.cost)

    @property
    def grade(self):
        return grade_for(self.profit, self.bps)

    @property
    def alert(self):
        return alert_for(self.profit, self.bps)


def build_entity(entity_id, revenue, cost):
    """Build an entity after validating all domain invariants."""
    if not valid_id(entity_id):
        raise ValueError("bad id")
    if not (0 <= revenue <= MAX_AMOUNT and 0 <= cost <= MAX_AMOUNT):
        raise ValueError("bad amount")
    return Entity(entity_id, int(revenue), int(cost))
