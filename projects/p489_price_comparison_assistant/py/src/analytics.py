"""Integer aggregate statistics for a single product."""


def totals_of(rows):
    values = []
    for offer in rows:
        values.append(offer.total())
    return values


def integer_mean(values):
    """Floor of the arithmetic mean; zero for an empty sample."""
    if len(values) == 0:
        return 0
    total = 0
    for value in values:
        total += value
    return total // len(values)


def integer_median(values):
    """Lower-middle median for even counts, avoiding any float math."""
    if len(values) == 0:
        return 0
    ordered = sorted(values)
    n = len(ordered)
    mid = n // 2
    if n % 2 == 1:
        return ordered[mid]
    return (ordered[mid - 1] + ordered[mid]) // 2


def mean_abs_deviation(values, mean):
    """Average absolute distance from the integer mean, floored."""
    if len(values) == 0:
        return 0
    acc = 0
    for value in values:
        if value > mean:
            acc += value - mean
        else:
            acc += mean - value
    return acc // len(values)


def outlier_count(values):
    """Count totals strictly above mean + 2 * mean-absolute-deviation."""
    if len(values) == 0:
        return 0
    mean = integer_mean(values)
    spread = mean_abs_deviation(values, mean)
    ceiling = mean + spread * 2
    count = 0
    for value in values:
        if value > ceiling:
            count += 1
    return count


def top_retailer(rows):
    """Retailer with the most buyable offers; ties break lexicographically."""
    counts = {}
    for offer in rows:
        if not offer.buyable():
            continue
        if offer.retailer in counts:
            counts[offer.retailer] += 1
        else:
            counts[offer.retailer] = 1
    best = None
    best_count = -1
    for name in counts:
        n = counts[name]
        if n > best_count:
            best = name
            best_count = n
        elif n == best_count and best is not None and name < best:
            best = name
    if best is None:
        return "-"
    return best


def report(product, all_rows, buyable_rows):
    """Assemble the STATS output block as a list of lines."""
    values = totals_of(buyable_rows)
    mean = integer_mean(values)
    if len(values) == 0:
        low = 0
        high = 0
    else:
        low = min(values)
        high = max(values)
    lines = []
    lines.append("COUNT %d" % len(all_rows))
    lines.append("BUYABLE %d" % len(values))
    lines.append("MIN %d" % low)
    lines.append("MAX %d" % high)
    lines.append("MEDIAN %d" % integer_median(values))
    lines.append("MEAN %d" % mean)
    lines.append("OUTLIERS %d" % outlier_count(values))
    lines.append("TOP_RETAILER %s" % top_retailer(buyable_rows))
    return lines


def savings(base_total, best_total):
    """Percentage saved relative to the reference price, in basis points."""
    if base_total <= 0:
        return 0
    delta = base_total - best_total
    if delta < 0:
        return 0
    return (delta * 10000) // base_total
