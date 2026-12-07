"""Statistical rollups, ranking, advisory selection, and formatting."""

from domain import ACTIVE, ROUTED
from lexer import LexError, optional_token, parse_id

REPORT_FACTIONS = ("A", "B", "ANY")


def median(values):
    """Compute an integer median without float rounding."""
    if not values:
        return 0
    ordered = sorted(values)
    middle = len(ordered) // 2
    if len(ordered) % 2 == 1:
        return ordered[middle]
    return (ordered[middle - 1] + ordered[middle]) // 2


def percentile90(values):
    """Return the nearest-rank ninetieth percentile as an integer."""
    if not values:
        return 0
    ordered = sorted(values)
    return ordered[(9 * len(ordered)) // 10]


def analyze(units):
    """Build all scalar rollups used by a report line."""
    powers = [unit.power for unit in units]
    active = sum(1 for unit in units if unit.status == ACTIVE)
    routed = sum(1 for unit in units if unit.status == ROUTED)
    total = sum(powers)
    control = sum(1 for unit in units
                  if unit.status == ACTIVE and unit.x >= 50)
    count = len(units)
    return {
        "units": count,
        "active": active,
        "routed": routed,
        "total_power": total,
        "mean_power": total // count if count else 0,
        "median_power": median(powers),
        "p90_power": percentile90(powers),
        "control": control,
    }


def choose_enemy(unit, units):
    """Pick nearest active enemy, then strongest, then lowest id."""
    enemies = [other for other in units
               if other.faction != unit.faction and other.status == ACTIVE]
    if not enemies:
        return None
    enemies.sort(key=lambda other: (
        abs(unit.x - other.x) + abs(unit.y - other.y),
        -other.power, other.uid,
    ))
    return enemies[0]


def advice_line(unit, units):
    """Derive exactly one actionable strategy recommendation."""
    if unit.status == ROUTED:
        return f"ADVICE unit={unit.uid} action=RECOVER need=25"
    if unit.supply < 20:
        return f"ADVICE unit={unit.uid} action=RESUPPLY need=20"
    enemy = choose_enemy(unit, units)
    if enemy is not None:
        distance = abs(unit.x - enemy.x) + abs(unit.y - enemy.y)
        return (f"ADVICE unit={unit.uid} action=ENGAGE "
                f"target={enemy.uid} distance={distance}")
    dx = 1 if unit.x < 50 else -1 if unit.x > 50 else 0
    dy = 1 if unit.y < 50 else -1 if unit.y > 50 else 0
    if dx == 0 and dy == 0:
        return f"ADVICE unit={unit.uid} action=HOLD"
    return f"ADVICE unit={unit.uid} action=ADVANCE dx={dx} dy={dy}"


class MetricsCalculator:
    """Coordinates report formatting and focus-unit advice."""

    def report(self, repo, fields):
        """Render aggregate report, rank board, and optional coaching line."""
        faction = optional_token(fields, "faction", "ANY", REPORT_FACTIONS)
        if faction == "ANY":
            units = repo.all_units()
        else:
            units = repo.faction_units(faction)
        focus = None
        if "focus" in fields:
            focus = parse_id(fields["focus"])
            focus = repo.get(focus)
            if focus is None:
                raise LexError("NOT_FOUND")
        data = analyze(units)
        line = (f"REPORT faction={faction} units={data['units']} "
                f"active={data['active']} routed={data['routed']} "
                f"total_power={data['total_power']} "
                f"mean_power={data['mean_power']} "
                f"median_power={data['median_power']} "
                f"p90_power={data['p90_power']} control={data['control']}")
        lines = [line]
        ranked = sorted(units, key=lambda unit: (
            -unit.power, -unit.supply, unit.uid,
        ))[:3]
        for rank, unit in enumerate(ranked, 1):
            lines.append(f"RANK n={rank} id={unit.uid} power={unit.power}")
        if focus is not None:
            lines.append(advice_line(focus, repo.all_units()))
        return lines
