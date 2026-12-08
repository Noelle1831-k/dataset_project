"""Integer statistical rollups and canonical summary formatting."""


def median(values):
    """Lower-middle average for even counts, using integer floor division."""
    if not values:
        return 0
    ordered = sorted(values)
    middle = len(ordered) // 2
    if len(ordered) % 2:
        return ordered[middle]
    return (ordered[middle - 1] + ordered[middle]) // 2


def percentile90(values):
    """Nearest-rank 90th percentile for a non-negative integer series."""
    if not values:
        return 0
    ordered = sorted(values)
    rank = (9 * len(ordered) + 9) // 10
    return ordered[rank - 1]


def mean(values):
    """Integer arithmetic mean; empty series is zero."""
    total = 0
    for value in values:
        total += value
    return total // len(values) if values else 0


class MetricsCalculator:
    """Build summary and robustness statistics from active performers."""

    def __init__(self, repository):
        self.repo = repository

    def _series(self, field):
        return [getattr(artist, field) for artist in self.repo.active()]

    def summary(self):
        fees = self._series("fee")
        draws = self._series("draw")
        draw_median = median(draws)
        outliers = sum(1 for draw in draws if draw > 2 * draw_median)
        profit = self.repo.total_revenue - self.repo.total_cost
        lines = [
            f"SUMMARY day={self.repo.day} lineup={self.repo.lineup} active={len(self.repo.active())} "
            f"capacity={self.repo.capacity} budget={self.repo.budget} "
            f"revenue={self.repo.total_revenue} cost={self.repo.total_cost} profit={profit} "
            f"attendance={self.repo.last_attendance} satisfaction={self.repo.last_satisfaction} "
            f"genres={self.repo.genre_count()}",
            f"STATS fee_mean={mean(fees)} fee_median={median(fees)} "
            f"draw_mean={mean(draws)} draw_median={draw_median} "
            f"draw_p90={percentile90(draws)} draw_outliers={outliers}",
        ]
        return lines
