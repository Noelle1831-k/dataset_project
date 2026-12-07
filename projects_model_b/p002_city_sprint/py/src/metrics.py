"""Statistical rollups and canonical output line formatting."""

from search import car_of_the_field


def floor_div(total, divisor):
    """Non-negative divisor floor division without float ties."""
    if total >= 0:
        return total // divisor
    return -((-total + divisor - 1) // divisor)


def median_value(values):
    """Return the lower-middle integer median or -1 for an empty sample."""
    if not values:
        return -1
    ordered = sorted(values)
    return ordered[(len(ordered) - 1) // 2]


def percentile_90(values):
    """Nearest-rank 90th percentile over completed sprint times."""
    if not values:
        return -1
    ordered = sorted(values)
    index = (len(ordered) * 9 + 9) // 10 - 1
    return ordered[max(0, min(index, len(ordered) - 1))]


def racer_line(racer):
    """Render the compact FILTER row for one entity."""
    return (f"RACER id={racer.racer_id} car={racer.car} status={racer.status} "
            f"score={racer.score} penalty={racer.penalty} net={racer.net()} "
            f"best={racer.best_ms} runs={racer.runs}")


def inspect_line(racer):
    """Render the richer INSPECT row for one entity."""
    return (f"RACER id={racer.racer_id} car={racer.car} pace={racer.pace} "
            f"grip={racer.grip} status={racer.status} score={racer.score} "
            f"penalty={racer.penalty} net={racer.net()} best={racer.best_ms} "
            f"runs={racer.runs}")


def render_filter(repository, rows):
    """Format a filtered listing with a count header."""
    lines = [f"FILTER count={len(rows)}"]
    lines.extend(racer_line(racer) for racer in rows)
    return lines


def render_leaderboard(metric, rows):
    """Format ranked rows using one-based positions."""
    lines = [f"LEADERBOARD metric={metric} count={len(rows)}"]
    for rank, (racer, value) in enumerate(rows, 1):
        lines.append(f"RANK {rank} id={racer.racer_id} value={value}")
    return lines


def render_report(repository):
    """Build the one-line aggregate race report."""
    counts = repository.status_counts()
    racers = repository.all()
    net_total = sum(racer.net() for racer in racers)
    average = floor_div(net_total, len(racers)) if racers else 0
    bests = [racer.best_ms for racer in racers if racer.runs > 0]
    return (f"REPORT total={len(racers)} ready={counts['READY']} "
            f"raced={counts['RACED']} penalty={counts['PENALTY']} "
            f"banned={counts['BANNED']} avg_net={average} "
            f"median_best={median_value(bests)} p90_best={percentile_90(bests)} "
            f"top_car={car_of_the_field(repository)}")
