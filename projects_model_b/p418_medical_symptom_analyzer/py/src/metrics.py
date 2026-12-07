"""Integer statistical rollups and their canonical renderings."""
from domain import condition_risk

HIGH_RISK_CUTOFF = 6000


class MetricsCalculator:
    """Computes registry-wide acuity statistics without floating point."""

    def __init__(self, registry):
        self.registry = registry

    def percentile_index(self, count, per_mille):
        index = (count * per_mille) // 1000
        if index > count - 1:
            return count - 1
        return index

    def summarize(self):
        values = self.registry.values()
        count = len(values)
        if count == 0:
            return {
                "count": 0, "mean": 0, "median": 0, "p90": 0,
                "outliers": 0, "symptoms": 0, "high_risk": 0,
            }
        acuities = sorted(cond.acuity for cond in values)
        total = 0
        for acuity in acuities:
            total += acuity
        mean = total // count
        median = acuities[(count - 1) // 2]
        p90 = acuities[self.percentile_index(count, 900)]
        outliers = 0
        for acuity in acuities:
            if acuity * 2 < mean or acuity * 2 > mean * 3:
                outliers += 1
        high_risk = 0
        for cond in values:
            if condition_risk(cond) >= HIGH_RISK_CUTOFF:
                high_risk += 1
        return {
            "count": count, "mean": mean, "median": median, "p90": p90,
            "outliers": outliers, "symptoms": len(self.registry.symptom_union()),
            "high_risk": high_risk,
        }


def render_report(summary):
    """Format the aggregate line with zero-padded semantics preserved."""
    return (
        "REPORT count=%d mean_acuity=%d median_acuity=%d p90_acuity=%d "
        "outliers=%d symptoms=%d high_risk=%d"
        % (
            summary["count"], summary["mean"], summary["median"], summary["p90"],
            summary["outliers"], summary["symptoms"], summary["high_risk"],
        )
    )


def build_report(registry):
    return [render_report(MetricsCalculator(registry).summarize())]
