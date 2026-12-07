"""Predicate filtering, stable ordering and top-K leaderboards."""


def filter_units(units, fields):
    """Apply all supplied role/status/min_score predicates."""
    selected = []
    for unit in units:
        if "role" in fields and unit.role != fields["role"]:
            continue
        if "status" in fields and unit.status != fields["status"]:
            continue
        if "min_score" in fields and unit.score < fields["min_score"]:
            continue
        selected.append(unit)
    selected.sort(key=lambda unit: unit.ident)
    return selected


def render_unit(unit):
    """Render one canonical unit row."""
    return (f"UNIT id={unit.ident} role={unit.role} status={unit.status} "
            f"hp={unit.hp} fuel={unit.fuel} ammo={unit.ammo} "
            f"score={unit.score} sorties={unit.sorties}")


def filter_lines(units, fields):
    """Format a FILTER response including its count header."""
    rows = filter_units(units, fields)
    lines = [f"RESULT count={len(rows)}"]
    for unit in rows:
        lines.append(render_unit(unit))
    return lines


def rank_units(units, limit):
    """Rank by score descending then identifier ascending."""
    ranked = sorted(units, key=lambda unit: (-unit.score, unit.ident))
    return ranked[:limit]


def leaderboard_lines(units, limit):
    """Format a bounded LEADERBOARD response with one-based ranks."""
    ranked = rank_units(units, limit)
    lines = [f"LEADERBOARD count={len(ranked)}"]
    rank = 1
    for unit in ranked:
        lines.append(f"RANK rank={rank} id={unit.ident} score={unit.score}")
        rank += 1
    return lines
