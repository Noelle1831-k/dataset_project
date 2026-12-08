"""Predicate filtering and deterministic multi-key leaderboard sorting."""
SORT_FIELDS = ("hp", "atk", "def", "spd", "energy")


def filter_units(units, side=None, role=None):
    """Apply side and role predicates without mutating the source."""
    return [unit for unit in units if (side is None or unit.side == side) and (role is None or unit.role == role)]


def sort_value(unit, field):
    """Map a public sort name to its integer attribute."""
    return unit.defense if field == "def" else getattr(unit, field)


def rank_units(units, field="hp", top=20):
    """Sort descending by field, breaking ties by identifier ascending."""
    if field not in SORT_FIELDS:
        raise ValueError("sort")
    ordered = sorted(units, key=lambda unit: (-sort_value(unit, field), unit.uid))
    return ordered[:top]


def report_ranks(units, field="hp"):
    """Yield stable ranking rows for the formatter."""
    rows = []
    for index, unit in enumerate(rank_units(units, field, len(units) or 1), 1):
        rows.append((index, unit, sort_value(unit, field)))
    return rows
