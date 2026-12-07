"""Predicate filtering, range scanning and top-K ranking."""
from lexer import decode_int, parse_kv


def filter_roads(registry, args):
    """List roads by status and optional minimum live flow."""
    kv = parse_kv(args, {"status", "min_flow"})
    status = kv.get("status")
    if status not in ("open", "closed", "all"):
        raise ValueError("ARG")
    minimum = decode_int(kv.get("min_flow", "0"), 0, 10**9)
    rows = [road for road in registry.ordered()
            if (status == "all" or (road.status() == status)) and road.flow >= minimum]
    ids = ",".join(road.road_id for road in rows) if rows else "-"
    return [f"OK FILTER status={status} count={len(rows)} roads={ids}"]


def top_congested(registry, limit):
    """Rank open roads by congestion, then accidents, then id."""
    rows = [road for road in registry.ordered() if not road.closed]
    rows.sort(key=lambda road: (-road.congestion_bps(), -road.accidents, road.road_id))
    return rows[:limit]


def render_top(registry, limit):
    """Render ranked ids for report output."""
    rows = top_congested(registry, limit)
    return ",".join(road.road_id for road in rows) if rows else "-"
