"""Integer statistical rollups and REPORT output formatting."""
from search import filter_units, rank_units, sort_value


def aggregate(units):
    """Compute count, totals, floor mean/median, p90, and energy mean."""
    hp_values = sorted(unit.hp for unit in units)
    count = len(hp_values)
    if count == 0:
        return {"units": 0, "hp_total": 0, "hp_mean": 0, "hp_median": 0, "hp_p90": 0, "energy_mean": 0}
    total = sum(hp_values)
    middle = hp_values[count // 2] if count % 2 else (hp_values[count // 2 - 1] + hp_values[count // 2]) // 2
    p90 = hp_values[(count - 1) * 9 // 10]
    energy = sum(unit.energy for unit in units) // count
    return {"units": count, "hp_total": total, "hp_mean": total // count,
            "hp_median": middle, "hp_p90": p90, "energy_mean": energy}


def render_report(units, field="hp", top=20):
    """Render REPORT header followed by ranked unit rows."""
    stats = aggregate(units)
    header = (f"REPORT units={stats['units']} hp_total={stats['hp_total']} hp_mean={stats['hp_mean']} "
              f"hp_median={stats['hp_median']} hp_p90={stats['hp_p90']} energy_mean={stats['energy_mean']}")
    lines = [header]
    for index, unit in enumerate(rank_units(units, field, min(top, len(units) or 1)), 1):
        value = sort_value(unit, field)
        lines.append(f"RANK n={index} id={unit.uid} side={unit.side} role={unit.role} "
                     f"sort={field} value={value} hp={unit.hp} energy={unit.energy}")
    return lines
