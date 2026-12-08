class MetricsCalculator:
    """Integer-only aggregate metrics and outlier reporting."""

    def evaluate(self, reg):
        rows = reg.all_rows()
        count = len(rows)
        total_cases = reg.total_cases()
        if count == 0:
            return ["REPORT count=0 cases=0 mean_cov=0 median_cov=0 p90_cov=0 outliers=0"]
        values = sorted(row.coverage for row in rows)
        total_cov = sum(values)
        mean_cov = total_cov // count
        median_cov = values[(count - 1) // 2]
        p90_cov = values[(9 * (count - 1)) // 10]
        flagged = [row for row in rows
                   if row.coverage < mean_cov - 1500 or row.coverage > mean_cov + 1500]
        lines = ["REPORT count=%d cases=%d mean_cov=%d median_cov=%d p90_cov=%d outliers=%d"
                 % (count, total_cases, mean_cov, median_cov, p90_cov, len(flagged))]
        for row in sorted(flagged, key=lambda item: item.sid):
            lines.append("FLAG %s coverage=%d" % (row.sid, row.coverage))
        return lines


def render_metrics(reg):
    return MetricsCalculator().evaluate(reg)
