"""Statistical rollups and canonical REPORT formatting."""
from search import format_ranking, median_value, nearest_percentile, rank_colors


class MetricsCalculator:
    """Compute integer-only board statistics for one repository."""

    __slots__ = ("repository",)

    def __init__(self, repository):
        self.repository = repository

    def counts(self):
        """Return occupancy counts for every palette color."""
        return self.repository.color_counts()

    def mean_x100(self, counts):
        """Return the integer mean occupancy scaled by one hundred."""
        total = 0
        for value in counts:
            total += value
        if not counts:
            return 0
        return (total * 100) // len(counts)

    def spread(self, counts):
        """Return max occupancy minus min occupancy."""
        if not counts:
            return 0
        return max(counts) - min(counts)

    def render(self):
        """Render the complete state and metric summary line."""
        state = self.repository.summary_state()
        status, size, colors, moves_left, score, cleared, target = state
        counts = self.counts()
        ranking = format_ranking(rank_colors(counts), 3)
        return (
            "OK REPORT status={} size={} colors={} moves_left={} "
            "score={} cleared={} target={} mean_x100={} median={} "
            "p90={} span={} max_combo={} top={}"
        ).format(
            status, size, colors, moves_left, score, cleared, target,
            self.mean_x100(counts), median_value(counts),
            nearest_percentile(counts, 90), self.spread(counts),
            self.repository.max_combo, ranking,
        )
