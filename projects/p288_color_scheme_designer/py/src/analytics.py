"""Aggregate palette statistics computed with floor integer arithmetic."""


def percentile_median(values):
    if not values:
        return 0
    ordered = sorted(values)
    size = len(ordered)
    mid = size // 2
    if size % 2 == 1:
        return ordered[mid]
    return (ordered[mid - 1] + ordered[mid]) // 2


def collect_stats(store):
    from ranking import score_of
    items = [store.get(item_id) for item_id in store.sorted_ids()]
    count = len(items)
    total_sat = 0
    total_bri = 0
    total_score = 0
    hues = []
    for item in items:
        total_sat += item["sat"]
        total_bri += item["bri"]
        total_score += score_of(item)
        hues.append(item["hue"])
    avg_sat = total_sat // count if count else 0
    avg_bri = total_bri // count if count else 0
    outliers = 0
    for item in items:
        spread = item["sat"] - avg_sat
        if spread < 0:
            spread = -spread
        if spread > 250:
            outliers += 1
    lines = []
    lines.append("STAT COUNT %d" % count)
    lines.append("STAT AVG_SAT %d" % avg_sat)
    lines.append("STAT AVG_BRI %d" % avg_bri)
    lines.append("STAT MEDIAN_HUE %d" % percentile_median(hues))
    lines.append("STAT MIN_HUE %d" % (min(hues) if hues else 0))
    lines.append("STAT MAX_HUE %d" % (max(hues) if hues else 0))
    lines.append("STAT TOTAL_SCORE %d" % total_score)
    lines.append("STAT OUTLIERS %d" % outliers)
    return lines
