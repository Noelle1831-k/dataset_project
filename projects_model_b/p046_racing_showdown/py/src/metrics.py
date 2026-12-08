"""Integer statistical rollups and canonical output formatters."""


def mean_floor(values):
    """Return the non-negative integer floor mean, or zero for no values."""
    if not values:
        return 0
    total = 0
    for value in values:
        total += value
    return total // len(values)


def lower_median(values):
    """Return the lower median using deterministic sorted ordering."""
    if not values:
        return 0
    ordered = sorted(values)
    return ordered[(len(ordered) - 1) // 2]


def percentile90(values):
    """Return the nearest-rank 90th percentile (ceiling of 0.9*n)."""
    if not values:
        return 0
    ordered = sorted(values)
    index = (9 * len(ordered) + 9) // 10 - 1
    if index < 0:
        index = 0
    return ordered[index]


def aggregate(cars):
    """Compute all score and distance summaries for a cohort."""
    scores = [car.score for car in cars]
    distances = [car.dist for car in cars]
    return {
        "count": len(cars),
        "mean_score": mean_floor(scores),
        "median_score": lower_median(scores),
        "p90_score": percentile90(scores),
        "mean_distance": mean_floor(distances),
    }


def car_line(car):
    """Render complete inspection telemetry in one canonical line."""
    return (
        "CAR id=%s team=%s speed=%d grip=%d boost=%d mode=%s aggression=%d "
        "dist=%d lap=%d energy=%d score=%d status=%s pos=%d"
        % (
            car.cid, car.team, car.speed, car.grip, car.boost, car.mode,
            car.aggression, car.dist, car.lap, car.energy, car.score,
            car.status, car.finish_pos,
        )
    )


def rank_line(rank, car):
    """Render one leaderboard row with stable field ordering."""
    return (
        "RANK n=%d id=%s team=%s score=%d dist=%d lap=%d energy=%d status=%s pos=%d"
        % (
            rank, car.cid, car.team, car.score, car.dist, car.lap,
            car.energy, car.status, car.finish_pos,
        )
    )


def metric_line(summary):
    """Render aggregate metrics without floating-point conversion."""
    return (
        "METRIC count=%d mean_score=%d median_score=%d p90_score=%d mean_distance=%d"
        % (
            summary["count"], summary["mean_score"], summary["median_score"],
            summary["p90_score"], summary["mean_distance"],
        )
    )
