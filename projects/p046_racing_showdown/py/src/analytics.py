"""Aggregate telemetry over the garage and the race ledger."""


def collect_scores(garage):
    scores = []
    for entry in garage.races:
        scores.append(entry["score"])
    return scores


def score_bounds(scores):
    if not scores:
        return (0, 0)
    best = scores[0]
    worst = scores[0]
    for value in scores:
        if value > best:
            best = value
        if value < worst:
            worst = value
    return (best, worst)


def score_mean(scores):
    """Integer floor mean; zero on an empty ledger (never divide by zero)."""
    if not scores:
        return 0
    total = 0
    for value in scores:
        total += value
    return total // len(scores)


def format_stats(garage):
    scores = collect_scores(garage)
    cars, races, upgrades, feats = garage.totals()
    best, worst = score_bounds(scores)
    mean = score_mean(scores)
    return "STATS cars=%d races=%d best=%d worst=%d mean=%d upgrades=%d feats=%d" % (
        cars,
        races,
        best,
        worst,
        mean,
        upgrades,
        feats,
    )


def cmd_stats(garage, args):
    if len(args) != 0:
        return "ERR BAD_ARG"
    return format_stats(garage)
