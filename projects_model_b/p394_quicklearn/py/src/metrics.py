"""Integer statistical rollups and catalogue-wide reporting."""

from domain import quick_score


def mean_value(values):
    """Compute a floor integer mean, or zero for an empty sequence."""
    total = 0
    for value in values:
        total += value
    if not values:
        return 0
    return total // len(values)


def median_value(sorted_values):
    """Compute the integer median of an already sorted non-empty sequence."""
    count = len(sorted_values)
    if count % 2 == 1:
        return sorted_values[count // 2]
    return (sorted_values[count // 2 - 1] + sorted_values[count // 2]) // 2


def percentile90(sorted_values):
    """Compute the nearest-rank 90th percentile without floating point."""
    count = len(sorted_values)
    index = ((90 * count + 99) // 100) - 1
    return sorted_values[index]


def build_report(repository):
    """Render the current catalogue statistics in one stable line."""
    entries = repository.all_entries()
    count = len(entries)
    categories = repository.category_count()
    if count == 0:
        ratings = []
        scores = []
    else:
        ratings = sorted(entry.rating for entry in entries)
        scores = sorted(quick_score(entry) for entry in entries)
    if ratings:
        median = median_value(ratings)
        p90 = percentile90(ratings)
    else:
        median = 0
        p90 = 0
    lines = ["OK REPORT total=%d categories=%d mean_rating=%d median_rating=%d p90_rating=%d mean_score=%d"
             % (count, categories, mean_value(ratings), median, p90, mean_value(scores))]
    return lines, False
