"""Integer statistical rollups and canonical report formatting."""

import domain


class MetricsCalculator:
    """Compute robust integer statistics without floating-point values."""

    def mean(self, values):
        """Floor mean of a non-empty integer sequence."""
        if not values:
            return 0
        total = 0
        for value in values:
            total += value
        return total // len(values)

    def median(self, values):
        """Lower-middle median for even counts to preserve integer parity."""
        if not values:
            return 0
        ordered = sorted(values)
        middle = len(ordered) // 2
        if len(ordered) % 2 == 1:
            return ordered[middle]
        return (ordered[middle - 1] + ordered[middle]) // 2

    def percentile(self, values, percent):
        """Nearest-rank percentile using a ceiling rank and zero-based index."""
        if not values:
            return 0
        ordered = sorted(values)
        rank = (len(ordered) * percent + 99) // 100
        index = max(0, rank - 1)
        return ordered[min(index, len(ordered) - 1)]

    def snapshot(self, segments):
        """Summarize congestion, delay, and volume across segments."""
        scores = [domain.congestion_bps(segment, 1) for segment in segments]
        delays = [domain.delay_sec(segment, 1) for segment in segments]
        total_volume = sum(segment.volume_vph for segment in segments)
        return {
            "segments": len(segments),
            "mean_congestion": self.mean(scores),
            "median_congestion": self.median(scores),
            "p90_congestion": self.percentile(scores, 90),
            "mean_delay": self.mean(delays),
            "total_volume": total_volume,
        }


CALCULATOR = MetricsCalculator()


def format_report(all_segments, matched, shown):
    """Render the report header followed by canonical segment rows."""
    summary = CALCULATOR.snapshot(all_segments)
    lines = ["REPORT matched=%d shown=%d segments=%d mean_congestion=%d "
             "median_congestion=%d p90_congestion=%d mean_delay=%d total_volume=%d"
             % (matched, len(shown), summary["segments"], summary["mean_congestion"],
                summary["median_congestion"], summary["p90_congestion"],
                summary["mean_delay"], summary["total_volume"])]
    for segment in shown:
        score = domain.congestion_bps(segment, 1)
        lines.append("SEG id=%s status=%s from=%s to=%s volume=%d congestion_bps=%d "
                     "delay_sec=%d length_m=%d"
                     % (segment.sid, domain.status_name(segment.status), segment.origin,
                        segment.dest, segment.volume_vph, score,
                        domain.delay_sec(segment, 1), segment.length_m))
    return lines
