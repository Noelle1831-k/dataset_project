"""Integer statistics, tier rollups and canonical output formatters."""

from domain import share_bp
from search import ancestors, filter_entities, rank_of


def compute_stats(entities, total):
    """Mean, median, p90, extremes and strict outlier count."""
    count = len(entities)
    if count == 0:
        return {"count": 0, "total": 0, "mean": 0, "median": 0, "p90": 0,
                "max": 0, "min": 0, "outliers": 0, "tiers": 0}
    mean = total // count
    asc = sorted(entities, key=lambda ent: (ent.nbytes, ent.ident))
    if count % 2 == 1:
        median = asc[count // 2].nbytes
    else:
        median = (asc[count // 2 - 1].nbytes + asc[count // 2].nbytes) // 2
    p90 = asc[(count - 1) * 90 // 100].nbytes
    outliers = sum(1 for ent in entities if ent.nbytes > 2 * mean)
    tiers = len({ent.tier for ent in entities})
    return {"count": count, "total": total, "mean": mean, "median": median,
            "p90": p90, "max": asc[-1].nbytes, "min": asc[0].nbytes,
            "outliers": outliers, "tiers": tiers}


def render_report(registry, pressure):
    """Header line plus tier rollups and top-3 ranking."""
    stats = compute_stats(ancestors(registry), registry.total)
    lines = ["OK REPORT count=" + str(stats["count"])
             + " total=" + str(stats["total"])
             + " mean=" + str(stats["mean"])
             + " median=" + str(stats["median"])
             + " p90=" + str(stats["p90"])
             + " max=" + str(stats["max"])
             + " min=" + str(stats["min"])
             + " outliers=" + str(stats["outliers"])
             + " tiers=" + str(stats["tiers"])
             + " pressure=" + pressure]
    buckets = {}
    for ent in registry.sorted_entities():
        pair = buckets.get(ent.tier, (0, 0))
        buckets[ent.tier] = (pair[0] + ent.nbytes, pair[1] + 1)
    ordered = sorted(buckets.items(), key=lambda kv: (-kv[1][0], kv[0]))
    for name, (nbytes, number) in ordered:
        lines.append("TIER bytes=" + str(nbytes) + " count=" + str(number)
                     + " name=" + name)
    for index, ent in enumerate(ancestors(registry)[:3]):
        lines.append("TOP rank=" + str(index + 1) + " id=" + ent.ident
                     + " bytes=" + str(ent.nbytes))
    return lines


def render_filter(registry, pairs):
    """Header plus one ROW line per shown match."""
    result = filter_entities(registry, pairs)
    lines = ["OK FILTER count=" + str(result["count"])
             + " total=" + str(result["total"])
             + " shown=" + str(len(result["rows"]))]
    for rank, ent in result["rows"]:
        lines.append("ROW rank=" + str(rank) + " id=" + ent.ident
                     + " path=" + ent.path + " tier=" + ent.tier
                     + " bytes=" + str(ent.nbytes) + " files=" + str(ent.files)
                     + " depth=" + str(ent.depth) + " status=" + ent.status)
    return lines


def render_inspect(registry, ident):
    """Single entity view with rank and integer share in basis points."""
    ent = registry.require(ident)
    rank, total_count = rank_of(registry, ident)
    return ("OK INSPECT id=" + ent.ident + " path=" + ent.path
            + " tier=" + ent.tier + " bytes=" + str(ent.nbytes)
            + " files=" + str(ent.files) + " depth=" + str(ent.depth)
            + " status=" + ent.status + " rank=" + str(rank)
            + " of=" + str(total_count) + " share_bp="
            + str(share_bp(ent.nbytes, registry.total)))
