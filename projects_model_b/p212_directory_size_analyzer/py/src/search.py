"""Predicate filtering, multi-key ordering and top-K ranking helpers."""

from domain import is_archived
from lexer import (
    BYTES_MAX, DEPTH_MAX, ParseError, to_choice, to_int, to_status, to_tier,
)

SORT_KEYS = ("bytes", "files", "depth", "path", "id")
ORDER_KEYS = ("asc", "desc")
FILTER_KEYS = ("tier", "status", "min_bytes", "max_bytes", "depth",
               "sort", "order", "limit")


def parse_criteria(pairs):
    """Decode FILTER arguments with documented defaults and bounds."""
    crit = {
        "tier": to_tier(pairs["tier"]) if "tier" in pairs else None,
        "status": to_status(pairs["status"]) if "status" in pairs else None,
        "min_bytes": to_int(pairs.get("min_bytes", "0"), "min_bytes", 0, BYTES_MAX),
        "max_bytes": to_int(pairs.get("max_bytes", str(BYTES_MAX)), "max_bytes", 0, BYTES_MAX),
        "depth": to_int(pairs["depth"], "depth", 0, DEPTH_MAX) if "depth" in pairs else None,
        "sort": to_choice(pairs.get("sort", "bytes"), "sort", SORT_KEYS),
        "order": to_choice(pairs.get("order", "desc"), "order", ORDER_KEYS),
        "limit": to_int(pairs.get("limit", "5"), "limit", 1, 50),
    }
    if crit["min_bytes"] > crit["max_bytes"]:
        raise ParseError("RANGE", "min_bytes exceeds max_bytes")
    return crit


def matches(ent, crit):
    """Conjunction of every supplied predicate."""
    if crit["tier"] is not None and ent.tier != crit["tier"]:
        return False
    if crit["status"] is not None and ent.status != crit["status"]:
        return False
    if crit["depth"] is not None and ent.depth != crit["depth"]:
        return False
    if ent.nbytes < crit["min_bytes"] or ent.nbytes > crit["max_bytes"]:
        return False
    return True


def primary_key(ent, sort_key):
    if sort_key == "bytes":
        return ent.nbytes
    if sort_key == "files":
        return ent.files
    if sort_key == "depth":
        return ent.depth
    if sort_key == "path":
        return ent.path
    return ent.ident


def order_rows(entities, sort_key, order):
    """Sort with id ascending as the final tie-break, independent of order."""
    rows = sorted(entities, key=lambda ent: ent.ident)
    rows.sort(key=lambda ent: primary_key(ent, sort_key), reverse=(order == "desc"))
    return rows


def filter_entities(registry, pairs):
    """Return shown rows plus matched count, bytes and rank metadata."""
    crit = parse_criteria(pairs)
    matched = [ent for ent in registry.sorted_entities() if matches(ent, crit)]
    ranked = order_rows(matched, crit["sort"], crit["order"])
    matched_total = sum(ent.nbytes for ent in ranked)
    shown = ranked[:crit["limit"]]
    rows = [(index + 1, ent) for index, ent in enumerate(shown)]
    return {"rows": rows, "count": len(ranked), "total": matched_total}


def ancestors(registry):
    """Entities sorted by bytes desc, id asc; used for ranks and top-K."""
    return order_rows(registry.sorted_entities(), "bytes", "desc")


def rank_of(registry, ident):
    """One-based size rank of an entity together with the total entity count."""
    ranked = ancestors(registry)
    for index, ent in enumerate(ranked):
        if ent.ident == ident:
            return index + 1, len(ranked)
    raise ParseError("NOT_FOUND", "unknown id")


def archived_count(registry):
    return sum(1 for ent in registry.sorted_entities() if is_archived(ent))
