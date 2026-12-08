"""Integer statistical rollups and canonical report formatting."""


class MetricsCalculator:
    """Compute aggregate descriptors over the live registry."""

    def __init__(self, registry):
        self.registry = registry

    def project_line(self, ident):
        """Render the full detail line for a single project."""
        item = self.registry.get(ident)
        if item is None:
            return None
        return (f"PROJECT id={item.ident} title={item.title} width={item.width} "
                f"height={item.height} style={item.style} filter={item.filter_name} "
                f"state={item.state} revision={item.revision} renders={item.renders} "
                f"score={item.score} checksum={item.checksum}")

    def summary_line(self):
        """Render a deterministic aggregate report or None when empty."""
        items = self.registry.ordered()
        total = len(items)
        if total == 0:
            return None
        ready = sum(1 for item in items if item.state == "READY")
        areas = sorted(item.width * item.height for item in items)
        width_total = sum(item.width for item in items)
        height_total = sum(item.height for item in items)
        score_total = sum(item.score for item in items)
        score_max = max(item.score for item in items)
        middle = total // 2
        if total % 2 == 0:
            median = (areas[middle - 1] + areas[middle]) // 2
        else:
            median = areas[middle]
        p90_index = (9 * total + 9) // 10 - 1
        return (f"SUMMARY count={total} ready={ready} draft={total - ready} "
                f"area_total={sum(areas)} width_avg={width_total // total} "
                f"height_avg={height_total // total} score_avg={score_total // total} "
                f"area_median={median} area_p90={areas[p90_index]} score_max={score_max}")
