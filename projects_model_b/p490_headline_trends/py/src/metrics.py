"""Statistical rollups (mean/median/p90/outliers) and output formatters."""

import lexer
from search import sort_articles

REPORT_KEYS = ("cat",)
INSPECT_KEYS = ("id",)


class MetricsCalculator:
    """Computes deterministic integer statistics over article cohorts."""

    def __init__(self, registry):
        self.registry = registry

    def cohort(self, cat):
        """Collect the cohort for a report scope."""
        return self.registry.by_category(cat)

    def median_of(self, values):
        """Floor-median of a sorted integer list (half-down on even counts)."""
        if not values:
            return 0
        ordered = sorted(values)
        n = len(ordered)
        mid = n // 2
        if n % 2 == 1:
            return ordered[mid]
        return (ordered[mid - 1] + ordered[mid]) // 2

    def percentile_of(self, values, pct):
        """Nearest-rank percentile using integer index arithmetic."""
        if not values:
            return 0
        ordered = sorted(values)
        idx = ((len(ordered) - 1) * pct) // 100
        return ordered[idx]

    def outlier_count(self, values, mean):
        """Count samples strictly above twice the cohort mean."""
        if mean <= 0:
            return 0
        limit = 2 * mean
        total = 0
        for value in values:
            if value > limit:
                total += 1
        return total

    def report(self, fields):
        """REPORT: emit count, mean, median, p90 and outlier count."""
        for key in fields:
            if key not in REPORT_KEYS:
                return ["ERR " + lexer.ERR_BAD_ARG]
        cat = None
        if "cat" in fields:
            cat, cerr = lexer.decode_category(fields["cat"])
            if cerr is not None:
                return ["ERR " + cerr]
        pool = self.cohort(cat)
        n = len(pool)
        if n == 0:
            return ["REPORT 0 0 0 0 0"]
        heats = []
        for article in pool:
            heats.append(article.heat())
        total = 0
        for value in heats:
            total += value
        mean = total // n
        median = self.median_of(heats)
        p90 = self.percentile_of(heats, 90)
        outliers = self.outlier_count(heats, mean)
        return ["REPORT %d %d %d %d %d" % (n, mean, median, p90, outliers)]

    def inspect(self, fields):
        """INSPECT: per-article insight row with rank and mean delta."""
        for key in fields:
            if key not in INSPECT_KEYS:
                return ["ERR " + lexer.ERR_BAD_ARG]
        if "id" not in fields:
            return ["ERR " + lexer.ERR_SYNTAX]
        hid = fields["id"]
        article = self.registry.get(hid)
        if article is None:
            return ["ERR NOT_FOUND"]
        pool = self.registry.all()
        n = len(pool)
        total = 0
        for item in pool:
            total += item.heat()
        mean = total // n if n > 0 else 0
        ranked = sort_articles(pool, "heat")
        rank = 0
        for index, item in enumerate(ranked):
            if item.hid == hid:
                rank = index + 1
                break
        delta = article.heat() - mean
        return ["INSIGHT %s %s %d %d %d %d %d %d" % (
            article.hid, article.cat, article.sent, article.reads,
            article.shares, article.heat(), rank, delta
        )]
