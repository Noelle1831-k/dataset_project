"""Integer-only statistical rollups and canonical report formatting."""


def mean_floor(total, count):
    """Return non-negative floor mean, or zero for an empty sample."""
    return total // count if count else 0


def median_value(values):
    """Return a floor median using the average of two central values."""
    if not values:
        return 0
    ordered = sorted(values)
    size = len(ordered)
    low = ordered[(size - 1) // 2]
    high = ordered[size // 2]
    return (low + high) // 2


def percentile(values, percent):
    """Select the nearest lower-rank percentile with integer indexing."""
    ordered = sorted(values)
    if not ordered:
        return 0
    return ordered[(len(ordered) - 1) * percent // 100]


def overall(values, players):
    """Build aggregate metrics for all committed rolls."""
    count = len(values)
    total = sum(values)
    return {
        "rolls": count,
        "total": total,
        "mean": mean_floor(total, count),
        "median": median_value(values),
        "high": max(values),
        "low": min(values),
        "players": players,
    }


def player_rows(records, players):
    """Aggregate per-player roll counts and integer means."""
    buckets = [[] for _ in range(players)]
    for record in records:
        buckets[record["player"] - 1].append(record["total"])
    result = []
    for index, values in enumerate(buckets, start=1):
        total = sum(values)
        result.append(
            {"id": index, "rolls": len(values), "total": total, "mean": mean_floor(total, len(values))}
        )
    return result


def ranked(rows):
    """Rank players by descending score, breaking ties by player id."""
    ordered = sorted(rows, key=lambda row: (-row["total"], row["id"]))
    result = []
    for position, row in enumerate(ordered, start=1):
        result.append({"id": row["id"], "score": row["total"], "rank": position})
    return result


def render_stats(records, players):
    """Render the STATS block with overall, player and ranking sections."""
    values = [record["total"] for record in records]
    summary = overall(values, players)
    lines = [
        "OK STATS rolls={} total={} mean={} median={} high={} low={}".format(
            summary["rolls"], summary["total"], summary["mean"],
            summary["median"], summary["high"], summary["low"]
        )
    ]
    rows = player_rows(records, players)
    for row in rows:
        lines.append(
            "PLAYER id={} rolls={} total={} mean={}".format(
                row["id"], row["rolls"], row["total"], row["mean"]
            )
        )
    for row in ranked(rows):
        lines.append("RANK id={} score={} rank={}".format(row["id"], row["score"], row["rank"]))
    return lines
