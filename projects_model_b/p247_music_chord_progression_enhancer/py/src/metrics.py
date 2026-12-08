"""Integer rollups and canonical report formatting."""


class MetricsCalculator:
    """Computes report statistics from chord score tuples."""

    __slots__ = ("rows",)

    def __init__(self, rows):
        self.rows = rows

    def count(self):
        return len(self.rows)

    def average_tension(self):
        if not self.rows:
            return 0
        total = 0
        for row in self.rows:
            total += row[1]
        return total // len(self.rows)

    def median_complexity(self):
        if not self.rows:
            return 0
        scores = sorted(row[3] for row in self.rows)
        return scores[len(scores) // 2]

    def top_three(self):
        ranked = sorted(self.rows, key=lambda row: (-row[3], row[0]))
        return ranked[:3]

    def render(self):
        """Produce the stable key=order REPORT block."""
        lines = [
            "COUNT {}".format(self.count()),
            "BEATS {}".format(sum(row[2] for row in self.rows)),
            "AVG_TENSION {}".format(self.average_tension()),
            "TOTAL_COMPLEXITY {}".format(sum(row[3] for row in self.rows)),
            "MEDIAN_COMPLEXITY {}".format(self.median_complexity()),
        ]
        top = self.top_three()
        if not top:
            lines.append("TOP NONE")
        else:
            for rank, row in enumerate(top, 1):
                lines.append("TOP {} {} {}".format(rank, row[0], row[3]))
        return lines
