"""Integer-only profiling statistics and quality report lines."""

from store import Store


def lower_median(values):
    return values[(len(values) - 1) // 2]


def score_stats(store):
    scores = sorted(row.score for row in store.all() if row.score >= 0)
    if not scores:
        return ["SCORE min=- max=- mean=- median=- q1=- q3=-"]
    total = 0
    for value in scores:
        total += value
    mean = total // len(scores)
    median = lower_median(scores)
    half = len(scores) // 2
    if half == 0:
        q1 = scores[0]
        q3 = scores[0]
    else:
        q1 = lower_median(scores[:half])
        q3 = lower_median(scores[len(scores) - half:])
    iqr = q3 - q1
    low2 = 2 * q1 - 3 * iqr
    high2 = 2 * q3 + 3 * iqr
    line = "SCORE min={} max={} mean={} median={} q1={} q3={}".format(
        scores[0], scores[-1], mean, median, q1, q3)
    outliers = []
    for row in store.all():
        if row.score < 0:
            continue
        twice = 2 * row.score
        if twice < low2 or twice > high2:
            outliers.append(str(row.id))
    ids = ",".join(outliers) if outliers else "-"
    return [line, "OUTLIERS count={} ids={}".format(len(outliers), ids)]


def city_stats(store):
    counts = {}
    for row in store.all():
        if row.city != "_":
            counts[row.city] = counts.get(row.city, 0) + 1
    if not counts:
        return "CITIES unique=0 top=-:0"
    ordered = sorted(counts.items(), key=lambda pair: (-pair[1], pair[0]))
    return "CITIES unique={} top={}:{}".format(len(counts), ordered[0][0], ordered[0][1])


def profile_report(store):
    missing_name = 0
    missing_score = 0
    missing_city = 0
    for row in store.all():
        if row.name == "_":
            missing_name += 1
        if row.score < 0:
            missing_score += 1
        if row.city == "_":
            missing_city += 1
    lines = ["COUNT {}".format(store.count())]
    lines.append("MISSING name={} score={} city={}".format(
        missing_name, missing_score, missing_city))
    lines.extend(score_stats(store))
    lines.append(city_stats(store))
    return lines
