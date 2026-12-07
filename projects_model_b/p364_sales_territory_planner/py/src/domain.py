"""Territory entity, invariants, and derived performance arithmetic."""
from dataclasses import dataclass, replace

INT_MAX = 1_000_000_000
SCORE_LOW = 4000
SCORE_STRONG = 7000


@dataclass
class Territory:
    """One active sales territory and its scorecard inputs."""

    tid: str
    region: str
    segment: str
    product: str
    quota: int
    rep: str
    revenue: int = 0
    customers: int = 0
    share: int = 0


def check_range(value, low, high):
    """Raise the protocol range error for an invalid scalar."""
    if value < low or value > high:
        raise ValueError("RANGE")
    return value


def make_territory(tid, region, segment, product, quota, rep,
                   revenue=0, customers=0, share=0):
    """Build an entity after enforcing all cross-field invariants."""
    return Territory(tid, region, segment, product,
                     check_range(quota, 0, INT_MAX), rep,
                     check_range(revenue, 0, INT_MAX),
                     check_range(customers, 0, INT_MAX),
                     check_range(share, 0, 10000))


def update_territory(entity, changes):
    """Return a copy with validated factual changes."""
    data = {
        "quota": check_range(changes.get("quota", entity.quota), 0, INT_MAX),
        "revenue": check_range(changes.get("revenue", entity.revenue), 0, INT_MAX),
        "customers": check_range(changes.get("customers", entity.customers), 0, INT_MAX),
        "share": check_range(changes.get("share", entity.share), 0, 10000),
        "rep": changes.get("rep", entity.rep),
    }
    return replace(entity, **data)


def attainment_bps(entity):
    """Return capped revenue attainment in basis points."""
    if entity.quota <= 0:
        return 0
    return min((entity.revenue * 10000) // entity.quota, 10000)


def customer_bps(entity):
    """Return capped customer-acquisition credit in basis points."""
    return min(entity.customers * 100, 10000)


def territory_score(entity):
    """Blend attainment, market share, and acquisition into 0..10000."""
    return (attainment_bps(entity) * 50 + entity.share * 25
            + customer_bps(entity) * 25) // 100


def coverage_label(score):
    """Classify coverage with inclusive lower thresholds."""
    if score < SCORE_LOW:
        return "LOW"
    if score >= SCORE_STRONG:
        return "STRONG"
    return "BALANCED"
