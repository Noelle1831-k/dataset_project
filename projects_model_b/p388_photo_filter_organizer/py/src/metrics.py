"""Statistical rollups and canonical output formatters."""

LOW_RATING = 60


def sorted_values(records):
    """Return the ratings of records sorted ascending."""
    values = [record.rating for record in records]
    values.sort()
    return values


def mean_int(values):
    """Return the floor mean of a non-negative integer list, or 0 when empty."""
    if not values:
        return 0
    total = 0
    for value in values:
        total += value
    return total // len(values)


def median_int(values):
    """Return the floor median (average of middles for even counts)."""
    if not values:
        return 0
    ordered = sorted(values)
    count = len(ordered)
    mid = count // 2
    if count % 2 == 1:
        return ordered[mid]
    return (ordered[mid - 1] + ordered[mid]) // 2


def percentile_int(values, numerator, denominator):
    """Return the value at floor(numerator*(n-1)/denominator) of a sorted list."""
    if not values:
        return 0
    ordered = sorted(values)
    index = (numerator * (len(ordered) - 1)) // denominator
    if index < 0:
        index = 0
    if index >= len(ordered):
        index = len(ordered) - 1
    return ordered[index]


def outliers(records, threshold=LOW_RATING):
    """Return records strictly below the rating threshold, sorted by id."""
    cold = [record for record in records if record.rating < threshold]
    cold.sort(key=lambda rec: rec.fid)
    return cold


def top_by_uses(records):
    """Return the most used record, tie-breaking by id ascending."""
    if not records:
        return None
    best = records[0]
    for record in records:
        if record.uses > best.uses:
            best = record
        elif record.uses == best.uses and record.fid < best.fid:
            best = record
    return best


def render_report(registry):
    """Build the deterministic REPORT block for the current registry state."""
    records = registry.values()
    lines = ["OK REPORT %d" % len(records)]
    categories = registry.category_counts()
    lines.append("CATEGORIES %d" % len(categories))
    for name, count in categories:
        lines.append("%s %d" % (name, count))
    styles = registry.style_counts()
    lines.append("STYLES %d" % len(styles))
    for name, count in styles:
        lines.append("%s %d" % (name, count))
    values = sorted_values(records)
    lines.append(
        "RATING mean=%d median=%d p90=%d min=%d max=%d"
        % (
            mean_int(values),
            median_int(values),
            percentile_int(values, 9, 10),
            values[0] if values else 0,
            values[-1] if values else 0,
        )
    )
    total_uses = 0
    for record in records:
        total_uses += record.uses
    top = top_by_uses(records)
    top_id = top.fid if top is not None else "-"
    lines.append(
        "USES total=%d mean=%d top=%s"
        % (total_uses, mean_int([record.uses for record in records]), top_id)
    )
    cold = outliers(records)
    lines.append("OUTLIERS %d" % len(cold))
    for record in cold:
        lines.append("%s %d" % (record.fid, record.rating))
    return lines


def render_inspect(record):
    """Build the INSPECT block for one record."""
    lines = ["OK INSPECT %s" % record.fid]
    lines.append("NAME %s" % (record.name if record.name else "-"))
    lines.append("CATEGORY %s" % record.category_text())
    lines.append("STYLE %s" % record.style)
    lines.append("RATING %d" % record.rating)
    lines.append("USES %d" % record.uses)
    lines.append("TAGS %d %s" % (len(record.tags), record.tag_text()))
    return lines
