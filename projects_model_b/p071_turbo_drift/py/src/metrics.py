"""Integer statistical rollups and canonical output formatters."""

def percentile(values, pct):
    """Select a nearest-lower percentile from a sorted integer list."""
    if not values:
        return 0
    index = ((len(values) - 1) * pct) // 100
    return values[index]

def median(values):
    """Compute an integer median, averaging the middle pair when needed."""
    if not values:
        return 0
    ordered = sorted(values)
    middle = len(ordered) // 2
    if len(ordered) % 2 == 1:
        return ordered[middle]
    return (ordered[middle - 1] + ordered[middle]) // 2

class MetricsCalculator:
    """Computes report statistics for the current garage."""

    def compute(self, cars, run_count):
        """Build a stable integer-only statistics dictionary."""
        values = sorted(car.best for car in cars)
        total = 0
        for value in values:
            total += value
        alerts = sum(1 for car in cars if car.alert)
        mean = total // len(values) if values else 0
        return {"cars": len(cars), "runs": run_count, "best": max(values) if values else 0,
                "total": total, "mean": mean, "median": median(values),
                "p90": percentile(values, 90), "alerts": alerts}

def render_report(stats):
    """Format one compact REPORT line."""
    return ("REPORT cars={cars} runs={runs} best={best} total={total} "
            "mean={mean} median={median} p90={p90} alerts={alerts}").format(**stats)

def render_rank(row):
    """Format one leaderboard row in its canonical field order."""
    return ("RANK rank={rank} car={car} best={best} total={total} "
            "runs={runs}").format(**row)
