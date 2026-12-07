"""Statistical rollups, technique scoring and canonical line formatters."""

from domain import flags_for, flags_text, grade_for


def technique_score(athlete):
    """Return the floor mean of sample accuracies as basis points."""
    if not athlete.samples:
        return 0
    total = 0
    for sample in athlete.samples:
        total += sample.accuracy
    return total // len(athlete.samples)


def angle_values(athlete):
    """Return captured angles sorted ascending for order statistics."""
    values = [sample.angle for sample in athlete.samples]
    values.sort()
    return values


def mean_angle(values):
    """Return the integer floor arithmetic mean of the angle list."""
    if not values:
        return 0
    total = 0
    for value in values:
        total += value
    return total // len(values)


def median_angle(values):
    """Return the lower-middle median of an ascending angle list."""
    if not values:
        return 0
    count = len(values)
    if count % 2 == 1:
        return values[count // 2]
    return (values[count // 2 - 1] + values[count // 2]) // 2


def percentile(values, percent):
    """Return the nearest-rank percentile using floor indexing."""
    if not values:
        return 0
    index = ((len(values) - 1) * percent) // 100
    return values[index]


def spread_of(values):
    """Return the max-minus-min range of an ascending angle list."""
    if not values:
        return 0
    return values[-1] - values[0]


def describe(athlete):
    """Collect score, grade, flags and order statistics for one athlete."""
    values = angle_values(athlete)
    score = technique_score(athlete)
    flags = flags_text(flags_for(athlete))
    return {
        "samples": len(athlete.samples),
        "score": score,
        "grade": grade_for(score),
        "flags": flags,
        "mean": mean_angle(values),
        "median": median_angle(values),
        "p90": percentile(values, 90),
        "min": values[0] if values else 0,
        "max": values[-1] if values else 0,
        "spread": spread_of(values),
    }


def format_eval(aid, stats):
    """Render the EVAL success line."""
    return "OK EVAL id={0} samples={1} score={2} grade={3} flags={4}".format(
        aid, stats["samples"], stats["score"], stats["grade"], stats["flags"]
    )


def format_report(aid, stats):
    """Render the REPORT success line."""
    return (
        "OK REPORT id={0} samples={1} mean={2} median={3} p90={4} min={5} "
        "max={6} spread={7} score={8} grade={9} flags={10}"
    ).format(
        aid, stats["samples"], stats["mean"], stats["median"], stats["p90"],
        stats["min"], stats["max"], stats["spread"], stats["score"],
        stats["grade"], stats["flags"],
    )


def format_row(aid, stats):
    """Render one FILTER result row."""
    return "ROW id={0} score={1} grade={2}".format(aid, stats["score"], stats["grade"])


def format_rank(position, aid, score):
    """Render one LEADERBOARD rank row."""
    return "RANK {0} id={1} score={2}".format(position, aid, score)
