"""Predicate filtering, range scans, and deterministic top-K ordering."""

from domain import LEVELS, ZONES
from lexer import LexError, decode_uint, reject_extra
from domain import DomainError, utilization


def asset_line(asset):
    """Render one asset in the canonical protocol shape."""
    util = utilization(asset)
    return "ASSET id=%s kind=%s zone=%s flow=%d capacity=%d util=%d" % (
        asset.ident, asset.kind, asset.zone, asset.flow, asset.capacity, util)


def sort_assets(assets, sort_key, order):
    """Sort by id or utilization, always breaking ties by id ascending."""
    if sort_key == "id":
        return sorted(assets, key=lambda asset: asset.ident,
                      reverse=(order == "desc"))
    if order == "desc":
        return sorted(assets, key=lambda asset: (-utilization(asset), asset.ident))
    return sorted(assets, key=lambda asset: (utilization(asset), asset.ident))


def handle_filter(registry, fields):
    """Apply all filter predicates and return matched/shown plus rows."""
    reject_extra(fields, {"kind", "zone", "level", "min_util", "max_util",
                          "sort", "order", "k"})
    kind = fields.get("kind")
    zone = fields.get("zone")
    level = fields.get("level")
    if kind is not None and kind not in ("road", "signal", "transit"):
        raise DomainError("ARG")
    if zone is not None and zone not in ZONES:
        raise DomainError("ARG")
    if level is not None and level not in LEVELS:
        raise DomainError("ARG")
    minimum = decode_uint(fields["min_util"]) if "min_util" in fields else None
    maximum = decode_uint(fields["max_util"]) if "max_util" in fields else None
    if minimum is not None and maximum is not None and minimum > maximum:
        raise DomainError("ARG")
    sort_key = fields.get("sort", "id")
    order = fields.get("order", "asc")
    if sort_key not in ("id", "util") or order not in ("asc", "desc"):
        raise DomainError("ARG")
    limit = decode_uint(fields["k"], 1000) if "k" in fields else None

    matched = []
    for asset in registry.sorted_assets():
        util = utilization(asset)
        if kind is not None and asset.kind != kind:
            continue
        if zone is not None and asset.zone != zone:
            continue
        if level is not None and congestion_level(util) != level:
            continue
        if minimum is not None and util < minimum:
            continue
        if maximum is not None and util > maximum:
            continue
        matched.append((asset, util))
    ordered = sort_assets([item[0] for item in matched], sort_key, order)
    shown = ordered if limit is None else ordered[:limit]
    lines = ["FILTER matched=%d shown=%d" % (len(matched), len(shown))]
    for asset in shown:
        lines.append(asset_line(asset))
    return lines


def congestion_level(util):
    """Local mirror of the domain band classifier for scan predicates."""
    if util <= 6000:
        return "LOW"
    if util <= 8500:
        return "MEDIUM"
    if util <= 10000:
        return "HIGH"
    return "CRITICAL"
