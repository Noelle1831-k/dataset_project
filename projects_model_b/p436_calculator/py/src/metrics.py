"""Integer statistics rollups and canonical response formatting."""
from __future__ import annotations

import domain
import search


class MetricsCalculator:
    """Computes exact integer statistics over ACTIVE records."""

    def __init__(self, registry):
        self.registry = registry

    def collect(self, kind):
        """Sorted micro-unit values for the requested scope."""
        values = [rec.value for rec in self.registry.active()
                  if kind == "ALL" or rec.kind == kind]
        values.sort()
        return values

    def mean(self, values):
        """Truncated-toward-zero arithmetic mean."""
        if not values:
            return 0
        return domain.trunc_div(sum(values), len(values))

    def median(self, values):
        """Lower-middle element for even counts."""
        if not values:
            return 0
        return values[(len(values) - 1) // 2]

    def percentile(self, values, pct):
        """Nearest-rank percentile with a clamped 1..100 percentage."""
        if not values:
            return 0
        rank = (pct * len(values) + 99) // 100
        if rank < 1:
            rank = 1
        return values[rank - 1]

    def deviation(self, values, mean):
        """Mean absolute deviation from the computed mean."""
        if not values:
            return 0
        total = 0
        for value in values:
            total += abs(value - mean)
        return domain.trunc_div(total, len(values))

    def outliers(self, values, mean, deviation):
        """Count values at least two deviations away from the mean."""
        if deviation == 0:
            return 0
        count = 0
        for value in values:
            if abs(value - mean) >= 2 * deviation:
                count += 1
        return count

    def report(self, kind):
        """Render the one-line REPORT block for a scope."""
        values = self.collect(kind)
        live, archived, issued = self.registry.totals()
        mean = self.mean(values)
        deviation = self.deviation(values, mean)
        lines = ["REPORT %s count=%d sum=%d min=%d max=%d mean=%d median=%d p90=%d mad=%d outliers=%d"
                 % (search.scope_label(kind), len(values), sum(values),
                    values[0] if values else 0, values[-1] if values else 0,
                    mean, self.median(values), self.percentile(values, 90),
                    deviation, self.outliers(values, mean, deviation))]
        lines.append("INVENTORY live=%d archived=%d issued=%d total=%d"
                     % (live, archived, issued, search.kind_total(self.registry, kind)))
        return lines


def render_inspect(record):
    """Format one INSPECT line, including revision stamps."""
    if record is None:
        return ["ERR NOT_FOUND"]
    return ["INSPECT %d %s %s %d %s %d %d"
            % (record.rid, record.name, record.kind, record.value,
               record.status, record.ops, record.rev)]
