"""Integer-scaled collection statistics and fixed report formatting."""

from registry import Registry


def _scaled_average(values):
    """Compute floor(sum(value * 100) / count) without float arithmetic."""
    if not values:
        return 0
    return (sum(values) * 100) // len(values)


def _scaled_median(values):
    """Compute the middle value x100, flooring the even-count midpoint."""
    if not values:
        return 0
    ordered = sorted(values)
    middle = len(ordered) // 2
    if len(ordered) % 2 == 1:
        return ordered[middle] * 100
    return (ordered[middle - 1] + ordered[middle]) * 100 // 2


def _nearest_rank(values, percent):
    """Return a nearest-rank percentile using integer ceiling arithmetic."""
    if not values:
        return 0
    ordered = sorted(values)
    rank = (percent * len(ordered) + 99) // 100
    if rank < 1:
        rank = 1
    if rank > len(ordered):
        rank = len(ordered)
    return ordered[rank - 1] * 100


def build_report(registry, counters):
    """Create all REPORT lines from a consistent collection snapshot."""
    books = registry.all_books()
    ratings = [book.rating for book in books]
    lines = ["REPORT"]
    lines.append("books=%d" % len(books))
    lines.append("shelves=%d" % len(registry.shelf_counts()))
    lines.append("mutations=%d" % counters.get("mutations", 0))
    lines.append("history=%d" % counters.get("history", 0))
    lines.append("rated=%d" % len(ratings))
    lines.append("avg_rating_x100=%d" % _scaled_average(ratings))
    lines.append("median_rating_x100=%d" % _scaled_median(ratings))
    lines.append("p90_rating_x100=%d" % _nearest_rank(ratings, 90))
    lines.append("low_rated=%d" % sum(1 for value in ratings if value < 3))
    for shelf in sorted(registry.shelf_counts()):
        members = [book for book in books if book.shelf == shelf]
        lines.append("SHELF name=%s count=%d avg_rating_x100=%d"
                     % (shelf, len(members), _scaled_average([b.rating for b in members])))
    return lines


class MetricsCalculator:
    """Small facade around pure statistical helpers for testable reporting."""

    def __init__(self, registry):
        self.registry = registry

    def average(self, values):
        return _scaled_average(values)

    def median(self, values):
        return _scaled_median(values)

    def percentile(self, values, percent):
        return _nearest_rank(values, percent)

    def report(self, counters):
        return build_report(self.registry, counters)
