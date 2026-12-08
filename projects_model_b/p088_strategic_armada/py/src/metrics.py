"""Fleet statistical rollups and canonical report formatting."""
from __future__ import annotations
from registry import Registry
from ops import OperationEngine

def median(values: list[int]) -> int:
    """Integer median with non-negative even-count averaging."""
    if not values:
        return 0
    ordered = sorted(values)
    mid = len(ordered) // 2
    if len(ordered) % 2:
        return ordered[mid]
    return (ordered[mid - 1] + ordered[mid]) // 2

def build_report(registry: Registry, engine: OperationEngine) -> list[str]:
    """Render counts, attack statistics, outliers, and leaderboard."""
    counts = registry.counts()
    ships = registry.all_ships()
    attacks = [ship.attack for ship in ships]
    total = 0
    for value in attacks:
        total += value
    mean = total // len(attacks) if attacks else 0
    maximum = max(attacks) if attacks else 0
    outliers = 0
    for value in attacks:
        if value > mean * 2:
            outliers += 1
    fleet = (f"FLEET ships={len(ships)} ready={counts['ready']} "
             f"deployed={counts['deployed']} destroyed={counts['destroyed']} "
             f"damaged={counts['damaged']} funds={engine.funds} fuel={engine.fuel} turn={engine.turn}")
    stats = (f"STATS totalAttack={total} meanAttack={mean} "
             f"medianAttack={median(attacks)} maxAttack={maximum} outliers={outliers}")
    leaders = sorted(ships, key=lambda ship: (-ship.attack, ship.ident))[:3]
    top = " ".join(f"{ship.ident}:{ship.attack}" for ship in leaders) if leaders else "-"
    return [fleet, stats, f"TOP {top}"]
