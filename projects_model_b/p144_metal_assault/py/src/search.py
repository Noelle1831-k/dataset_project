"""Predicate filtering, deterministic ordering and top-K selection."""
from domain import ACTIVE, KIA


def filter_units(units, role=None, status=None):
    """Return units matching optional role and status predicates."""
    result = []
    for unit in units:
        if role is not None and unit.role != role:
            continue
        if status is not None and unit.status != status:
            continue
        result.append(unit)
    return result


def rank_key(unit):
    """Stable multi-key ordering: score, attack and identifier."""
    return (-unit.score(), -unit.atk, unit.eid)


def ranking(units, limit):
    """Sort by rank_key and return at most limit rows."""
    ordered = sorted(units, key=rank_key)
    if limit <= 0:
        return []
    return ordered[:limit]


def status_label(unit):
    """Expose the canonical two-state status token."""
    return KIA if unit.status == KIA else ACTIVE
