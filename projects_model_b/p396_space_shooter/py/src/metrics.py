"""Statistical rollups and canonical text formatters for reports."""

from domain import ACTIVE


def render_state(reg):
    """Render the complete ship state and living-target count."""
    ship = reg.ship
    active, _ = reg.counters()
    return [
        f"STATE x={ship.x} y={ship.y} power={ship.power} hull={ship.hull} "
        f"shield={ship.shield} fuel={ship.fuel} credits={ship.credits} "
        f"score={ship.score} kills={ship.kills} active={active}"
    ]


def enemy_statistics(reg):
    """Compute exact integer mean, median, extremes, and kill ratio."""
    active, destroyed = reg.counters()
    hps = sorted(e.hp for e in reg.enemies.values() if e.status == ACTIVE)
    total = 0
    for value in hps:
        total += value
    count = len(hps)
    mean = total // count if count else 0
    if count == 0:
        median = 0
    elif count % 2 == 1:
        median = hps[count // 2]
    else:
        median = (hps[count // 2 - 1] + hps[count // 2]) // 2
    maximum = hps[-1] if count else 0
    minimum = hps[0] if count else 0
    ratio = reg.ship.kills * 10000 // reg.spawned if reg.spawned else 0
    return {
        "spawned": reg.spawned, "active": active, "destroyed": destroyed,
        "kills": reg.ship.kills, "score": reg.ship.score,
        "credits": reg.ship.credits, "fuel": reg.ship.fuel,
        "mean": mean, "median": median, "maximum": maximum,
        "minimum": minimum, "ratio": ratio,
    }


def render_stats(reg):
    """Format one stable aggregate statistics record."""
    data = enemy_statistics(reg)
    return [
        f"STATS spawned={data['spawned']} active={data['active']} "
        f"destroyed={data['destroyed']} kills={data['kills']} score={data['score']} "
        f"credits={data['credits']} fuel={data['fuel']} meanhp={data['mean']} "
        f"medianhp={data['median']} maxhp={data['maximum']} "
        f"minhp={data['minimum']} killratio={data['ratio']}"
    ]
