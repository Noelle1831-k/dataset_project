"""Aggregate audit statistics and integer report formatting."""

from store import BAND_CRITICAL, BAND_HIGH, BAND_LOW, BAND_MEDIUM, risk_band, risk_score


def lower_median(values):
    if not values:
        return 0
    values.sort()
    index = (len(values) - 1) // 2
    return values[index]


def band_counter(flows):
    counts = {BAND_CRITICAL: 0, BAND_HIGH: 0, BAND_MEDIUM: 0, BAND_LOW: 0}
    for flow in flows:
        band = risk_band(risk_score(flow))
        counts[band] += 1
    return counts


def stat_report(store):
    flows = store.all_flows()
    count = len(flows)
    total = 0
    max_score = 0
    sizes = []
    if count == 0:
        return "STAT 0 0 0 0 0 0 0 0 0"
    for flow in flows:
        total += flow["bytes"]
        sizes.append(flow["bytes"])
        score = risk_score(flow)
        if score > max_score:
            max_score = score
    mean = total // count
    median = lower_median(sizes)
    counts = band_counter(flows)
    return "STAT %d %d %d %d %d %d %d %d %d" % (
        count,
        total,
        mean,
        median,
        max_score,
        counts[BAND_CRITICAL],
        counts[BAND_HIGH],
        counts[BAND_MEDIUM],
        counts[BAND_LOW],
    )
