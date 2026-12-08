"""Statistical rollups and canonical output formatters."""

NO_FRONT = "-"


def compute_stats(reg):
    """Aggregate live-unit counts, fronts and exact integer power statistics."""
    live = reg.live_units()
    deployed = [u for u in live if u.status == "DEPLOYED"]
    reserve = [u for u in live if u.status == "RESERVE"]
    fronts = set()
    for unit in live:
        if unit.front != NO_FRONT:
            fronts.add(unit.front)
    powers = [u.power() for u in live]
    powers.sort()
    total = sum(powers)
    count = len(powers)
    if count == 0:
        mean = 0
        median = 0
        maximum = 0
    else:
        mean = total // count
        if count % 2 == 1:
            median = powers[count // 2]
        else:
            median = (powers[count // 2 - 1] + powers[count // 2]) // 2
        maximum = powers[-1]
    return {"units": count, "deployed": len(deployed),
            "reserve": len(reserve), "destroyed": reg.destroyed,
            "fronts": len(fronts), "total_power": total, "mean_power": mean,
            "median_power": median, "max_power": maximum}


def render_stats(stats):
    """Render the single canonical STATS output line."""
    return ("STATS units=%d deployed=%d reserve=%d destroyed=%d fronts=%d "
            "total_power=%d mean_power=%d median_power=%d max_power=%d"
            % (stats["units"], stats["deployed"], stats["reserve"],
               stats["destroyed"], stats["fronts"], stats["total_power"],
               stats["mean_power"], stats["median_power"], stats["max_power"]))


def render_unit(unit):
    """Render one filtered unit row."""
    return ("UNIT %s %s %d %d %s %s %d"
            % (unit.uid, unit.kind, unit.strength, unit.supply, unit.front,
               unit.status, unit.power()))


def render_rank(index, unit):
    """Render one leaderboard row with a one-based rank."""
    return "RANK %d %s %d" % (index, unit.uid, unit.power())
