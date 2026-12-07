"""Integer statistics and canonical output formatters."""


def median(values):
    """Lower-middle integer median for even populations."""
    if not values:
        return 0
    ordered = sorted(values)
    middle = len(ordered) // 2
    if len(ordered) % 2:
        return ordered[middle]
    return (ordered[middle - 1] + ordered[middle]) // 2


def summarize(missions):
    """Build the aggregate counters rendered by REPORT."""
    total = 0
    maximum = 0
    values = []
    for mission in missions:
        total += mission.science
        values.append(mission.science)
        maximum = max(maximum, mission.science)
    count = len(values)
    mean = total // count if count else 0
    return {"count": count, "total": total, "mean": mean, "median": median(values), "max": maximum}


def render_summary(summary):
    """Render one stable SUMMARY record."""
    return (f"SUMMARY missions={summary['count']} science_total={summary['total']} "
            f"science_mean={summary['mean']} science_median={summary['median']} "
            f"science_max={summary['max']}")


def render_mission(mission):
    """Render a detailed inspection record."""
    return (f"MISSION id={mission.mid} at={mission.at} fuel={mission.fuel}/{mission.fuel_max} "
            f"hull={mission.hull}/{mission.hull_max} credits={mission.credits} "
            f"science={mission.science} scans={mission.scans} lab={mission.lab} alerts={mission.alerts}")


def render_rank(place, mission):
    """Render one leaderboard row."""
    return (f"RANK rank={place} id={mission.mid} science={mission.science} "
            f"fuel={mission.fuel} hull={mission.hull} at={mission.at}")
