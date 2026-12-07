"""Integer statistical rollups and stable report formatting."""


def percentile(sorted_values, percent):
    if not sorted_values:
        return 0
    index = (percent * len(sorted_values) + 99) // 100 - 1
    return sorted_values[index]


def median(sorted_values):
    count = len(sorted_values)
    if count == 0:
        return 0
    middle = count // 2
    if count % 2 == 1:
        return sorted_values[middle]
    return (sorted_values[middle - 1] + sorted_values[middle]) // 2


def report(registry, args):
    if args:
        return ["ERR ARG"]
    items = registry.ordered()
    scores = sorted(expr.score for expr in items)
    total = 0
    for expr in items:
        total += expr.score
    count = len(items)
    mean = total // count if count else 0
    high = sum(1 for expr in items if expr.score >= 9000)
    regions = len({expr.region for expr in items})
    active = sum(1 for expr in items if expr.status == "active")
    ranked = sorted(items, key=lambda expr: (-expr.score, expr.ident))
    top = ranked[0].ident if ranked else "-"
    line = ("REPORT ENTRIES=%d ACTIVE=%d REGIONS=%d HIGH=%d MEAN=%d MEDIAN=%d "
            "P90=%d TOP=%s") % (count, active, regions, high, mean,
                                median(scores), percentile(scores, 90), top)
    return [line]
