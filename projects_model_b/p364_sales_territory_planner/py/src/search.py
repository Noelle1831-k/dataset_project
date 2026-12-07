"""Predicate filtering, multi-key ranking, and top-K rendering."""
from domain import attainment_bps, territory_score


def matches_filters(entity, filters):
    """Apply exact taxonomy filters and an inclusive score floor."""
    if "region" in filters and entity.region != filters["region"]:
        return False
    if "segment" in filters and entity.segment != filters["segment"]:
        return False
    if "product" in filters and entity.product != filters["product"]:
        return False
    if "min_score" in filters and territory_score(entity) < filters["min_score"]:
        return False
    return True


def ranking_key(entity):
    """Deterministic multi-key ordering: score, attainment, revenue, ID."""
    return (-territory_score(entity), -attainment_bps(entity),
            -entity.revenue, entity.tid)


def rank_entities(registry, filters, limit):
    """Filter the repository, sort, and retain the best `limit` rows."""
    selected = [entity for entity in registry.entities()
                if matches_filters(entity, filters)]
    selected.sort(key=ranking_key)
    return selected[:limit]


def render_leaderboard(rows):
    """Render a header plus one canonical row per ranked territory."""
    lines = [f"OK LEADERBOARD N={len(rows)}"]
    for position, entity in enumerate(rows, start=1):
        score = territory_score(entity)
        lines.append(
            f"RANK={position} ID={entity.tid} SCORE={score} "
            f"ATTAINMENT_BPS={attainment_bps(entity)} "
            f"REVENUE={entity.revenue} CUSTOMERS={entity.customers} "
            f"SHARE={entity.share}"
        )
    return "\n".join(lines)
