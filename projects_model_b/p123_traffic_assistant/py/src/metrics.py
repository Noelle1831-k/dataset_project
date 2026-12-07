"""Statistical rollups and canonical report formatting."""

from domain import CONGESTED_FLOW


def lower_median(values):
    """Lower median of an already ascending integer list."""
    if not values:
        return 0
    return values[(len(values) - 1) // 2]


def percentile_lower(values, numerator, denominator):
    """Nearest-lower percentile of an ascending integer list."""
    if not values:
        return 0
    return values[(len(values) - 1) * numerator // denominator]


class MetricsCalculator:
    """Derives the three canonical REPORT lines from a repository view."""

    def __init__(self, repo):
        self.repo = repo

    def summarise(self):
        segs = self.repo.ordered()
        if not segs:
            raise ValueError("ERR EMPTY")
        count = len(segs)
        qualities = sorted(seg.quality for seg in segs)
        flows = [seg.flow for seg in segs]
        congested = 0
        total_length = 0
        quality_sum = 0
        flow_sum = 0
        accident_sum = 0
        for seg in segs:
            if seg.flow >= CONGESTED_FLOW:
                congested += 1
            total_length += seg.length
            quality_sum += seg.quality * 100
            flow_sum += seg.flow
            accident_sum += seg.accidents
        lines = []
        lines.append("REPORT count=%d congested=%d total_length=%d rev=%d"
                     % (count, congested, total_length, self.repo.rev))
        lines.append("QUALITY mean_bp=%d median=%d p90=%d spread=%d"
                     % (quality_sum // count, lower_median(qualities),
                        percentile_lower(qualities, 9, 10),
                        qualities[-1] - qualities[0]))
        lines.append("FLOW mean=%d max=%d min=%d accidents=%d"
                     % (flow_sum // count, max(flows), min(flows), accident_sum))
        return lines


def render_report(repo):
    """Convenience facade used by the command router."""
    return MetricsCalculator(repo).summarise()
