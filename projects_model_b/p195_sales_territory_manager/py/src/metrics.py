"""Integer statistics, representative aggregation and output rendering."""

from domain import territory_score, canonical_territory


def mean_score(territories):
    """Return the floored mean attainment score across rows."""
    if not territories:
        return 0
    total = 0
    for territory in territories:
        total += territory_score(territory)
    return total // len(territories)


def median_potential(territories):
    """Return the lower median of potential values."""
    if not territories:
        return 0
    values = sorted(territory.potential for territory in territories)
    return values[(len(values) - 1) // 2]


def render_filter(territories):
    """Render filtered rows followed by an aggregate summary."""
    lines = ["RESULT {}".format(len(territories))]
    for territory in territories:
        lines.append(canonical_territory(territory))
    total = sum(territory.potential for territory in territories)
    lines.append("SUMMARY {} mean_score={} median_potential={} total_potential={}".format(
        len(territories), mean_score(territories), median_potential(territories), total
    ))
    return lines


def aggregate(territories):
    """Aggregate active territories into per-representative totals."""
    totals = {}
    for territory in territories:
        row = totals.get(territory.rep_id)
        if row is None:
            row = {"rep": territory.rep_id, "actual": 0, "target": 0, "potential": 0, "count": 0}
            totals[territory.rep_id] = row
        row["actual"] += territory.actual
        row["target"] += territory.target
        row["potential"] += territory.potential
        row["count"] += 1
    return sorted(totals.values(), key=lambda row: row["rep"])


def leaderboard(territories, limit, metric):
    """Rank representative aggregates and render a top-K table."""
    rows = aggregate(territories)
    for row in rows:
        row["score"] = row["actual"] * 10000 // row["target"]
    rows.sort(key=lambda row: (-row[metric], -row["score"], row["rep"]))
    shown = rows[:limit]
    lines = ["LEADERBOARD {}".format(len(shown))]
    for position, row in enumerate(shown, start=1):
        lines.append("RANK {} {} {} {} {} {} {}".format(
            position, row["rep"], row["score"], row["actual"],
            row["target"], row["potential"], row["count"]
        ))
    return lines
