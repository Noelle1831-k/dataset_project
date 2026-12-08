"""Integer statistical rollups and canonical report formatting."""
import domain


class MetricsCalculator:
    """Computes portfolio statistics without floating-point arithmetic."""

    def summarize(self, records):
        """Build a full statistics dictionary from a record snapshot."""
        values = [record.bps for record in records]
        count = len(values)
        ordered = sorted(values)
        total_lines = sum(record.total for record in records)
        covered_lines = sum(record.covered for record in records)
        total_bps = covered_lines * domain.BPS_SCALE // total_lines if total_lines else 0
        buckets = self.bucket_counts(records)
        return {
            "files": count,
            "lines": total_lines,
            "covered": covered_lines,
            "coverage_bps": total_bps,
            "mean_bps": sum(values) // count if count else 0,
            "median_bps": self.median(ordered),
            "p90_bps": self.p90(ordered),
            "critical": buckets[domain.HEAT_CRITICAL],
            "low": buckets[domain.HEAT_LOW],
            "moderate": buckets[domain.HEAT_MODERATE],
            "high": buckets[domain.HEAT_HIGH],
        }

    def median(self, ordered_values):
        """Return the exact integer median, averaging with floor division."""
        count = len(ordered_values)
        if count == 0:
            return 0
        middle = count // 2
        if count % 2 == 1:
            return ordered_values[middle]
        return (ordered_values[middle - 1] + ordered_values[middle]) // 2

    def p90(self, ordered_values):
        """Return a deterministic lower-rank 90th percentile."""
        if not ordered_values:
            return 0
        index = (len(ordered_values) - 1) * 90 // 100
        return ordered_values[index]

    def bucket_counts(self, records):
        """Count heat-band membership across all records."""
        counts = {
            domain.HEAT_CRITICAL: 0,
            domain.HEAT_LOW: 0,
            domain.HEAT_MODERATE: 0,
            domain.HEAT_HIGH: 0,
        }
        for record in records:
            counts[record.heat] += 1
        return counts


def report_line(summary):
    """Render the one-line aggregate report in fixed field order."""
    return (
        "REPORT files=%d lines=%d covered=%d coverage_bps=%d mean_bps=%d "
        "median_bps=%d p90_bps=%d critical=%d low=%d moderate=%d high=%d"
        % (
            summary["files"],
            summary["lines"],
            summary["covered"],
            summary["coverage_bps"],
            summary["mean_bps"],
            summary["median_bps"],
            summary["p90_bps"],
            summary["critical"],
            summary["low"],
            summary["moderate"],
            summary["high"],
        )
    )
