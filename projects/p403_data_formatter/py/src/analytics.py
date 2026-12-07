"""Aggregate statistics with integer-only arithmetic."""


def median_score(scores):
    n = len(scores)
    if n == 0:
        return 0
    if n % 2 == 1:
        return scores[n // 2]
    return (scores[n // 2 - 1] + scores[n // 2]) // 2


def stats_report(store):
    records = store.all_records()
    n = len(records)
    if n == 0:
        return [
            "COUNT 0", "ACTIVE 0", "SCORE_SUM 0", "SCORE_MEAN 0",
            "SCORE_MEDIAN 0", "SCORE_MIN 0", "SCORE_MAX 0",
            "DISTINCT_CITY 0", "DUP_NAMES 0", "TOP_CITY -",
        ]
    total = 0
    active = 0
    scores = []
    cities = set()
    city_counts = {}
    names = set()
    for record in records:
        total += record["score"]
        active += record["active"]
        scores.append(record["score"])
        cities.add(record["city"])
        names.add(record["name"])
        city_counts[record["city"]] = city_counts.get(record["city"], 0) + 1
    scores.sort()
    top_city = min(city_counts.keys(), key=lambda city: (-city_counts[city], city))
    return [
        "COUNT %d" % n,
        "ACTIVE %d" % active,
        "SCORE_SUM %d" % total,
        "SCORE_MEAN %d" % (total // n),
        "SCORE_MEDIAN %d" % median_score(scores),
        "SCORE_MIN %d" % scores[0],
        "SCORE_MAX %d" % scores[-1],
        "DISTINCT_CITY %d" % len(cities),
        "DUP_NAMES %d" % (n - len(names)),
        "TOP_CITY %s" % top_city,
    ]
