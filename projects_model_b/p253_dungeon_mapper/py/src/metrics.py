"""Integer statistical rollups and canonical report rendering."""

from domain import KINDS


def median(values):
    """Return the lower-middle or floor-average middle value."""
    if not values:
        return 0
    ordered = sorted(values)
    middle = len(ordered) // 2
    if len(ordered) % 2 == 1:
        return ordered[middle]
    return (ordered[middle - 1] + ordered[middle]) // 2


def nearest_rank_p90(values):
    """Return the nearest-rank 90th percentile using integer indices."""
    if not values:
        return 0
    ordered = sorted(values)
    index = (9 * len(ordered) - 1) // 10
    if index >= len(ordered):
        index = len(ordered) - 1
    return ordered[index]


def summarize(registry):
    """Compute all report values without floating point arithmetic."""
    tiles = registry.all_tiles()
    scores = []
    values = []
    risks = []
    for tile in tiles:
        scores.append(tile.score(registry.degree(tile.tile_id)))
        values.append(tile.value)
        risks.append(tile.risk)
    count = len(tiles)
    score_total = sum(scores)
    value_total = sum(values)
    risk_total = sum(risks)
    mean = score_total // count if count else 0
    risk_average = risk_total // count if count else 0
    high_risk = sum(1 for risk in risks if risk >= 60)
    isolated = sum(
        1 for tile in tiles if registry.degree(tile.tile_id) == 0)
    return {
        "count": count,
        "used": registry.used,
        "links": len(registry.links),
        "value_total": value_total,
        "risk_average": risk_average,
        "mean": mean,
        "median": median(scores),
        "p90": nearest_rank_p90(scores),
        "high_risk": high_risk,
        "isolated": isolated,
        "kinds": {kind: 0 for kind in KINDS},
    }


def report(registry):
    """Render the five-line deterministic dungeon summary."""
    stats = summarize(registry)
    kinds = stats["kinds"]
    for tile in registry.tiles.values():
        kinds[tile.kind] += 1
    lines = [
        "REPORT cells={} budget_used={} links={}".format(
            stats["count"], stats["used"], stats["links"]),
        "REPORT value_total={} risk_avg={}".format(
            stats["value_total"], stats["risk_average"]),
        "REPORT score_mean={} score_median={} score_p90={}".format(
            stats["mean"], stats["median"], stats["p90"]),
        "REPORT high_risk={} isolated={}".format(
            stats["high_risk"], stats["isolated"]),
    ]
    kind_text = " ".join(
        "{}={}".format(kind, kinds[kind]) for kind in KINDS)
    lines.append("REPORT kind " + kind_text)
    return lines
