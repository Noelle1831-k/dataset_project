"""Integer statistical rollups and report formatting."""

from search import leaderboard


class MetricsCalculator:
    """Computes count, mean, median and maximum over live layer ink."""

    def __init__(self, registry):
        self.registry = registry

    def compute(self):
        strokes, erases, coverage = self.registry.totals()
        layers = self.registry.layers.values()
        count = len(layers)
        if count == 0:
            return {"layers": 0, "strokes": 0, "erases": 0, "coverage": 0,
                    "mean": 0, "median": 0, "max": 0}
        values = sorted(item.coverage for item in layers)
        middle = count // 2
        if count % 2 == 0:
            median = (values[middle - 1] + values[middle]) // 2
        else:
            median = values[middle]
        return {"layers": count, "strokes": strokes, "erases": erases,
                "coverage": coverage, "mean": coverage // count,
                "median": median, "max": values[-1]}

    def render(self, top_count):
        """Render STATS followed by ranked TOP rows."""
        stats = self.compute()
        lines = [("STATS layers=%d strokes=%d erases=%d coverage=%d mean=%d median=%d max=%d"
                  % (stats["layers"], stats["strokes"], stats["erases"], stats["coverage"],
                     stats["mean"], stats["median"], stats["max"]))]
        for rank, layer in enumerate(leaderboard(self.registry, top_count), start=1):
            lines.append("TOP %d id=%s coverage=%d z=%d"
                         % (rank, layer.layer_id, layer.coverage, layer.z))
        return lines
