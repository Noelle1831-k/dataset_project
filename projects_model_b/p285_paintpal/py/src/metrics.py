"""Integer-only statistical rollups and canonical PaintPal report formatting."""

from domain import BRUSHES


class MetricsCalculator:
    """Computes deterministic aggregates from the live repository."""

    def __init__(self, registry, engine):
        self.registry = registry
        self.engine = engine

    @staticmethod
    def median(values):
        ordered = sorted(values)
        size = len(ordered)
        if size == 0:
            return 0
        middle = size // 2
        if size % 2 == 1:
            return ordered[middle]
        return (ordered[middle - 1] + ordered[middle]) // 2

    @staticmethod
    def percentile90(values):
        ordered = sorted(values)
        if not ordered:
            return 0
        index = (90 * len(ordered) - 1) // 100
        return ordered[index]

    def report(self):
        rows = self.registry.values()
        total = len(rows)
        opacity_total = 0
        size_total = 0
        min_size = 0
        max_size = 0
        opacities = []
        sizes = []
        for row in rows:
            opacity_total += row.opacity
            size_total += row.size
            opacities.append(row.opacity)
            sizes.append(row.size)
        if sizes:
            min_size = min(sizes)
            max_size = max(sizes)
        mean = opacity_total // total if total else 0
        alerts = self.engine.alert_counts()
        brushes = self.registry.count_by_brush()
        lines = [
            "REPORT total=%d" % total,
            "OPACITY mean=%d median=%d p90=%d" %
            (mean, self.median(opacities), self.percentile90(opacities)),
            "OPACITY low=%d high=%d" % (alerts["low"], alerts["high"]),
            "SIZE total=%d min=%d max=%d" % (size_total, min_size, max_size),
            "ALERT oversize=%d" % alerts["oversize"],
        ]
        breakdown = []
        for brush in BRUSHES:
            breakdown.append("%s=%d" % (brush, brushes[brush]))
        lines.append("BRUSH " + " ".join(breakdown))
        return lines
