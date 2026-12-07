"""Revenue source entities and domain invariants."""
from dataclasses import dataclass

CATEGORIES = ("product", "service", "subscription", "other")
STATUS_OK = "OK"
STATUS_ERR = "ERR"
MAX_MONEY = 1000000000


@dataclass
class Source:
    """One revenue stream with an integer-cent ledger."""

    source_id: str
    name: str
    category: str
    target: int
    revenue: int = 0


def validate_word(value, field):
    """Reject empty, oversized, or reserved-looking identifiers."""
    if not value or len(value) > 32 or any(ch in "=:" for ch in value):
        raise ValueError(field)
    return value


def build_source(source_id, name, category, target):
    """Construct and validate a fresh zero-revenue source."""
    validate_word(source_id, "id")
    validate_word(name, "name")
    if category not in CATEGORIES:
        raise ValueError("category")
    if target < 0 or target > MAX_MONEY:
        raise ValueError("target")
    return Source(source_id, name, category, target)


def clone_source(source):
    """Snapshot a source so rollback cannot alias live state."""
    return Source(source.source_id, source.name, source.category,
                  source.target, source.revenue)


def attainment_bps(source):
    """Return integer basis points; a zero target yields zero."""
    if source.target <= 0:
        return 0
    return source.revenue * 10000 // source.target


def is_over_target(source):
    """Use inclusive attainment for the report's target counters."""
    return source.revenue >= source.target
