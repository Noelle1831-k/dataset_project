"""Statistical rollups (mean, median, percentile, outliers) and formatting."""

from domain import KIND_ORDER, OUTLIER_DELTA, VISIBLE_MAG
from lexer import LexError


def trunc_div(num, den):
    """Integer division truncating toward zero, matching C and JS semantics."""
    if den <= 0:
        raise LexError("ARG")
    if num >= 0:
        return num // den
    return -((-num) // den)


def median_of(values):
    """Median of an ascending integer list, truncating even-length averages."""
    n = len(values)
    if n % 2 == 1:
        return values[n // 2]
    return trunc_div(values[n // 2 - 1] + values[n // 2], 2)


def percentile_of(values, pct):
    """Nearest-rank percentile index: ceil(pct*n/100) - 1."""
    n = len(values)
    rank = (pct * n + 99) // 100
    if rank < 1:
        rank = 1
    if rank > n:
        rank = n
    return values[rank - 1]


class MetricsCalculator:
    """Computes the REPORT rollup for the shared registry."""

    def __init__(self, registry):
        self.registry = registry

    def snapshot(self):
        """Collect counters and the ascending magnitude sample."""
        mags = [ent.mag for ent in self.registry.all_entities()]
        mags.sort()
        total = len(mags)
        total_sum = 0
        for mag in mags:
            total_sum += mag
        return mags, total, total_sum

    def run(self, tokens):
        """Return the OK/STAT/END block for one REPORT command."""
        if tokens:
            raise LexError("SYNTAX")
        mags, total, total_sum = self.snapshot()
        if total == 0:
            raise LexError("EMPTY")
        mean = trunc_div(total_sum * 100, total)
        median = median_of(mags)
        p90 = percentile_of(mags, 90)
        visible = 0
        outliers = 0
        for mag in mags:
            if mag <= VISIBLE_MAG:
                visible += 1
            delta = mag - median
            if delta < 0:
                delta = -delta
            if delta > OUTLIER_DELTA:
                outliers += 1
        kinds = [self.registry.count_of(kind) for kind in KIND_ORDER]
        head = ("OK REPORT total=%d stars=%d planets=%d galaxies=%d nebulas=%d clusters=%d"
                % (total, kinds[0], kinds[1], kinds[2], kinds[3], kinds[4]))
        stat = ("STAT mag_mean_x100=%d mag_median_x10=%d p90_x10=%d visible=%d faint=%d outliers=%d"
                % (mean, median, p90, visible, total - visible, outliers))
        return [head, stat, "END REPORT"]
