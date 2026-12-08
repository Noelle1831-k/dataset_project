"""Integer statistical rollups and canonical output formatters."""


class MetricsCalculator:
    """Computes deterministic aggregate values without floating point."""

    @staticmethod
    def mean(values):
        if not values:
            return 0
        total = 0
        for value in values:
            total += value
        return total // len(values)

    @staticmethod
    def median(values):
        if not values:
            return 0
        ordered = sorted(values)
        middle = len(ordered) // 2
        if len(ordered) % 2:
            return ordered[middle]
        return (ordered[middle - 1] + ordered[middle]) // 2

    @staticmethod
    def percentile(values, percentile):
        """Nearest-rank percentile over a non-empty integer sample."""
        if not values:
            return 0
        ordered = sorted(values)
        rank = (percentile * len(ordered) + 99) // 100
        if rank < 1:
            rank = 1
        if rank > len(ordered):
            rank = len(ordered)
        return ordered[rank - 1]

    @staticmethod
    def summary(videos):
        coverages = [video.coverage_bp() for video in videos]
        return {
            "count": len(videos),
            "mean_cov_bp": MetricsCalculator.mean(coverages),
            "median_cov_bp": MetricsCalculator.median(coverages),
        }


def report_line(video):
    """Render one stable report record."""
    summary = MetricsCalculator.summary([video])
    return "REPORT vid=%s dur_ms=%d cues=%d cov_bp=%d chars=%d gaps=%d" % (
        video.vid, video.dur_ms, len(video.cues), summary["mean_cov_bp"],
        video.chars(), video.gaps())


def rank_line(position, video):
    return "RANK %d vid=%s cues=%d cov_bp=%d chars=%d" % (
        position, video.vid, len(video.cues), video.coverage_bp(), video.chars())


def leaderboard_lines(selected, total):
    """Render ranked records followed by a deterministic aggregate footer."""
    if not selected:
        return ["LEADERBOARD empty"]
    lines = []
    for position, video in enumerate(selected, 1):
        lines.append(rank_line(position, video))
    summary = MetricsCalculator.summary(selected)
    lines.append("END count=%d mean_cov_bp=%d" % (
        summary["count"], summary["mean_cov_bp"]))
    return lines


def error_line(code):
    return "ERR " + code
