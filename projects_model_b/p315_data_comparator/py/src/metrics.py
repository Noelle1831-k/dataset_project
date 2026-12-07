"""Integer-only column rollups and report rendering."""
from domain import ordered_ids


def floor_div(numerator, denominator):
    """Floor toward negative infinity without float rounding."""
    if numerator >= 0:
        return numerator // denominator
    return -((-numerator + denominator - 1) // denominator)


def median_int(values):
    """Return the lower-middle integer median of a sorted non-empty list."""
    count = len(values)
    middle = count // 2
    if count % 2 == 1:
        return values[middle]
    return floor_div(values[middle - 1] + values[middle], 2)


def column_stats(values):
    """Compute min/max, scaled centres, MAD and an outlier count."""
    ordered = sorted(values)
    count = len(ordered)
    total = sum(ordered)
    median = median_int(ordered)
    deviations = sorted(abs(value - median) for value in ordered)
    mad = median_int(deviations)
    outliers = 0
    for value in ordered:
        if abs(value - median) > 2 * mad:
            outliers += 1
    mean_milli = floor_div(total * 1000, count)
    if count % 2 == 1:
        median_milli = median * 1000
    else:
        median_milli = floor_div((ordered[count // 2 - 1] + ordered[count // 2]) * 1000, 2)
    return ordered[0], ordered[-1], mean_milli, median_milli, mad, outliers


def format_report(dataset):
    """Render a stable multi-line report; empty datasets have no COL rows."""
    lines = [f"REPORT {dataset.ident} rows={dataset.row_count()} cols={dataset.ncols}"]
    if not dataset.rows:
        return lines
    for index in range(dataset.ncols):
        values = [dataset.rows[row_id][index] for row_id in ordered_ids(dataset)]
        low, high, mean_milli, median_milli, mad, outliers = column_stats(values)
        lines.append(f"COL {index + 1} min={low} max={high} mean_milli={mean_milli} "
                     f"median_milli={median_milli} mad={mad} outliers={outliers}")
    return lines
