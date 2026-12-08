"""Integer statistical rollups and canonical output formatters."""


def territory_fields(territory):
    """Return the canonical 'key=value' field sequence for a province."""
    return ("id={} owner={} terrain={} income={} troops={} defense={} "
            "fort={} develop={} gold={}".format(
                territory.tid, territory.owner, territory.terrain,
                territory.income, territory.troops, territory.defense,
                territory.fort, territory.develop, territory.gold))


def render_inspect(territory):
    """Format one INSPECT record."""
    return "TERRITORY " + territory_fields(territory)


def render_filter(rows):
    """Format a filtered territory report with its exact row count."""
    lines = ["OK REPORT mode=filter count={}".format(len(rows))]
    for territory in rows:
        lines.append("T " + territory_fields(territory))
    return lines


def render_leaderboard(rows):
    """Format owner score rows in already-ranked order."""
    lines = ["OK REPORT mode=leaderboard count={}".format(len(rows))]
    for row in rows:
        lines.append(("R owner={} territories={} troops={} income={} gold={} "
                      "score={}").format(
                          row["owner"], row["territories"], row["troops"],
                          row["income"], row["gold"], row["score"]))
    return lines


def statistics(items):
    """Compute exact floor-based distribution statistics for territory income."""
    incomes = sorted(item.income for item in items)
    count = len(incomes)
    if count == 0:
        return {"count": 0, "total": 0, "mean": 0, "median": 0,
                "p90": 0, "minimum": 0, "maximum": 0}
    total = sum(incomes)
    mean = total // count
    middle = count // 2
    if count % 2:
        median = incomes[middle]
    else:
        median = (incomes[middle - 1] + incomes[middle]) // 2
    rank = (90 * count + 99) // 100 - 1
    p90 = incomes[max(0, min(count - 1, rank))]
    return {"count": count, "total": total, "mean": mean, "median": median,
            "p90": p90, "minimum": incomes[0], "maximum": incomes[-1]}


def render_stats(items, owner_count):
    """Render one global statistical summary line."""
    stats = statistics(items)
    troops = sum(item.troops for item in items)
    gold = sum(item.gold for item in items)
    return ("OK REPORT mode=stats territories={} owners={} total_troops={} "
            "total_income={} total_gold={} mean_income={} median_income={} "
            "p90_income={} min_income={} max_income={}").format(
                stats["count"], owner_count, troops, stats["total"], gold,
                stats["mean"], stats["median"], stats["p90"],
                stats["minimum"], stats["maximum"])
