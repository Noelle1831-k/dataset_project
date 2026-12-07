from ranking import by_deviation, sort_by_value


def trunc_div(numerator, denominator):
    if denominator == 0:
        return 0
    negative = (numerator < 0) != (denominator < 0)
    left = abs(numerator)
    right = abs(denominator)
    quotient = left // right
    return -quotient if negative else quotient


def median_of_sorted(values):
    count = len(values)
    if count == 0:
        return 0
    middle = count // 2
    if count % 2 == 1:
        return values[middle]
    return trunc_div(values[middle - 1] + values[middle], 2)


def compute_stats(store, metric):
    items = store.for_metric(metric)
    count = len(items)
    if count == 0:
        return (0, 0, 0, 0, 0, 0)
    total = 0
    minimum = items[0].value
    maximum = items[0].value
    for item in items:
        total += item.value
        if item.value < minimum:
            minimum = item.value
        if item.value > maximum:
            maximum = item.value
    values = []
    for item in sort_by_value(items):
        values.append(item.value)
    mean = trunc_div(total, count)
    median = median_of_sorted(values)
    return (count, total, minimum, maximum, mean, median)


def cmd_stats(store, metric):
    stats = compute_stats(store, metric)
    fields = [metric, str(stats[0]), str(stats[1]), str(stats[2])]
    fields.extend([str(stats[3]), str(stats[4]), str(stats[5])])
    return ["STATS " + " ".join(fields)]


def cmd_outliers(store, metric, factor):
    items = store.for_metric(metric)
    ordered = sort_by_value(items)
    values = [item.value for item in ordered]
    center = median_of_sorted(values)
    deviations = [abs(value - center) for value in values]
    deviations.sort()
    mad = median_of_sorted(deviations)
    threshold = factor * mad
    flagged = []
    for item in items:
        deviation = abs(item.value - center)
        if deviation > threshold:
            flagged.append(item)
    ranked = by_deviation(flagged, center)
    lines = ["OUTLIERS " + metric + " " + str(factor) + " " + str(len(ranked))]
    for item in ranked:
        deviation = abs(item.value - center)
        lines.append("OUT " + item.ident + " " + str(item.value) + " " + str(deviation))
    return lines


def cmd_report(store):
    metrics = store.metrics()
    lines = ["REPORT " + str(len(metrics))]
    for metric in metrics:
        stats = compute_stats(store, metric)
        fields = [metric, str(stats[0]), str(stats[1]), str(stats[2])]
        fields.extend([str(stats[3]), str(stats[4])])
        lines.append("METRIC " + " ".join(fields))
    return lines
