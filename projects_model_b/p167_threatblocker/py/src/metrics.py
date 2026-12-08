"""Integer statistical rollups over risk scores."""
import domain


def sorted_scores(rows):
    """Ascending score vector."""
    return sorted(entity.score() for entity in rows)


def mean_score(values):
    """Floor-average, zero for an empty sample."""
    if not values:
        return 0
    return sum(values) // len(values)


def median_score(values):
    """Lower-middle for odd counts, floored middle pair otherwise."""
    if not values:
        return 0
    size = len(values)
    if size % 2 == 1:
        return values[size // 2]
    return (values[size // 2 - 1] + values[size // 2]) // 2


def percentile_score(values, permille):
    """Nearest-rank percentile using integer arithmetic only."""
    if not values:
        return 0
    index = ((len(values) - 1) * permille) // 1000
    return values[index]


def count_outliers(values, mean):
    """Scores strictly above mean + 25 are treated as outliers."""
    total = 0
    for score in values:
        if score > mean + domain.OUTLIER_DELTA:
            total += 1
    return total


def report_line(rows, scope):
    """Render the canonical REPORT line."""
    values = sorted_scores(rows)
    mean = mean_score(values)
    median = median_score(values)
    p90 = percentile_score(values, 900)
    outliers = count_outliers(values, mean)
    total_bytes = sum(entity.nbytes for entity in rows)
    return (f"OK REPORT scope={scope} count={len(values)} mean={mean} "
            f"median={median} p90={p90} outliers={outliers} bytes={total_bytes}")
