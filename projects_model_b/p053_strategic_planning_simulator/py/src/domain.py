"""Strategic-plan entities, sector constants and scoring invariants."""
from dataclasses import dataclass

SECTORS = ("civil", "defense", "research", "infra")
SECTOR_WEIGHTS = {"civil": 0, "defense": 3, "research": 2, "infra": 1}
SECTOR_MULTS = {"civil": 9500, "defense": 11000, "research": 10500, "infra": 9000}
STATUS_PENDING = "pending"
STATUS_ACTIVE = "active"
STATUS_COMPLETE = "complete"


@dataclass
class Plan:
    """Mutable plan record; ordering is handled by the registry."""

    pid: str
    sector: str
    priority: int
    cost: int
    progress: int = 0
    spent: int = 0


def valid_token(text, limit):
    """Validate a compact lowercase identifier used by scenario and plan IDs."""
    if not text or len(text) > limit:
        return False
    allowed = "abcdefghijklmnopqrstuvwxyz0123456789_"
    return all(ch in allowed for ch in text)


def valid_sector(sector):
    return sector in SECTOR_WEIGHTS


def plan_status(plan):
    """Derive status solely from progress so rollback needs no extra state."""
    if plan.progress >= plan.cost:
        return STATUS_COMPLETE
    if plan.progress > 0:
        return STATUS_ACTIVE
    return STATUS_PENDING


def ratio_bp(plan):
    """Return completion in basis points using non-negative floor division."""
    return (plan.progress * 10000) // plan.cost


def score_plan(plan):
    """Combine completion, priority and sector into a stable integer score."""
    multiplier = 12 + plan.priority * 3 + SECTOR_WEIGHTS[plan.sector]
    return (ratio_bp(plan) * multiplier) // 100


def grade_for(score):
    """Map a score to one of five deterministic letter grades."""
    if score >= 2200:
        return "A"
    if score >= 1600:
        return "B"
    if score >= 1000:
        return "C"
    if score >= 500:
        return "D"
    return "F"


def effective_gain(amount, sector):
    """Apply the sector multiplier and guarantee at least one progress unit."""
    gain = (amount * SECTOR_MULTS[sector]) // 10000
    return 1 if gain < 1 else gain
