"""Integer statistical rollups and canonical report formatting."""
import domain
import search


class MetricsCalculator:
    """Derives count/summary statistics from the registry task list."""

    def aggregate(self, tasks):
        """Compute mean, floor-median, nearest-rank p90 and band counters."""
        count = len(tasks)
        durations = sorted(task.dur for task in tasks)
        total = 0
        for value in durations:
            total += value
        if count == 0:
            return {
                "count": 0, "total": 0, "mean": 0, "median": 0, "p90": 0,
                "overdue": 0, "bands": domain.band_counts([]),
            }
        mean = total // count
        mid = count // 2
        if count % 2 == 1:
            median = durations[mid]
        else:
            median = (durations[mid - 1] + durations[mid]) // 2
        index = (9 * count + 9) // 10 - 1
        index = min(max(index, 0), count - 1)
        overdue = 0
        for task in tasks:
            if task.due == 0:
                overdue += 1
        return {
            "count": count, "total": total, "mean": mean, "median": median,
            "p90": durations[index], "overdue": overdue,
            "bands": domain.band_counts(tasks),
        }

    def report_lines(self, tasks):
        """Render the canonical REPORT block including the TOP ranking."""
        stats = self.aggregate(tasks)
        bands = stats["bands"]
        header = (
            "REPORT count=%d total=%d mean=%d median=%d p90=%d overdue=%d "
            "bands=%d/%d/%d/%d" % (
                stats["count"], stats["total"], stats["mean"], stats["median"],
                stats["p90"], stats["overdue"], bands[domain.BAND_NOW],
                bands[domain.BAND_SOON], bands[domain.BAND_NEAR],
                bands[domain.BAND_LATER]))
        lines = [header]
        for task in search.top_k(tasks, 3):
            lines.append("TOP %s score=%d" % (task.tid, task.score()))
        lines.append("END count=%d" % stats["count"])
        return lines


def render_error(code, detail, has_detail=True):
    """Render a single canonical ERR line."""
    if has_detail and detail:
        return "ERR %s %s" % (code, detail)
    return "ERR %s" % code
