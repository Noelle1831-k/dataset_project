"""Integer statistical rollups and report rendering."""


def summarize(values):
    """Compute count, sum, floor mean, median and nearest-rank p90."""
    ordered = sorted(values)
    count = len(ordered)
    total = 0
    for value in ordered:
        total += value
    if count == 0:
        return {"count": 0, "total": 0, "mean": 0, "median": 0, "p90": 0}
    mean = total // count
    if count % 2 == 1:
        median = ordered[count // 2]
    else:
        median = (ordered[count // 2 - 1] + ordered[count // 2]) // 2
    p90_index = (9 * count + 9) // 10 - 1
    return {
        "count": count,
        "total": total,
        "mean": mean,
        "median": median,
        "p90": ordered[p90_index],
    }


def report_lines(repo):
    """Build one deterministic REPORT summary from current state."""
    units = repo.ordered()
    scores = [unit.score for unit in units]
    stats = summarize(scores)
    counts = repo.counts()
    top = "NONE"
    if units:
        holder = min(units, key=lambda unit: (-unit.score, unit.ident))
        top = holder.ident
    total_sorties = 0
    for unit in units:
        total_sorties += unit.sorties
    line = (f"REPORT units={stats['count']} active={counts['ACTIVE']} "
            f"damaged={counts['DAMAGED']} down={counts['DOWN']} "
            f"total_score={stats['total']} mean={stats['mean']} "
            f"median={stats['median']} p90={stats['p90']} "
            f"sorties={total_sorties} ops={repo.operations} top={top}")
    return [line]
