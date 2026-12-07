"""Predicate filtering, deterministic ordering, and leaderboard queries."""

from functools import cmp_to_key

from domain import KINDS, metric_value
from lexer import CliError, parse_int, reject_unknown
from metrics import compute_stats, entity_line, stats_line


def _compare(left, right, sort_key, descending):
    """Compare two entities by primary key, then always by ascending id."""
    if sort_key == "name":
        a, b = left.name, right.name
    elif sort_key == "radius":
        a, b = left.radius_km, right.radius_km
    elif sort_key == "period":
        a, b = left.period_days, right.period_days
    else:
        a, b = left.orbit_km, right.orbit_km
    if a != b:
        if descending:
            return -1 if a > b else 1
        return -1 if a < b else 1
    return -1 if left.ident < right.ident else (1 if left.ident > right.ident else 0)


def _select(registry, args, allowed):
    """Apply kind/parent predicates and return a fresh list."""
    reject_unknown(args, allowed)
    kind = args.get("kind")
    parent = args.get("parent")
    if kind is not None and kind not in KINDS:
        raise CliError("ERR ARG")
    selected = []
    for entity in registry.items():
        if kind is not None and entity.kind != kind:
            continue
        if parent is not None and entity.parent != parent:
            continue
        selected.append(entity)
    return selected


def filter_command(registry, args):
    """Run FILTER and return its COUNT plus BODY output lines."""
    selected = _select(registry, args, {"kind", "parent", "sort", "order", "limit"})
    sort_key = args.get("sort", "orbit")
    order = args.get("order", "asc")
    if sort_key not in ("orbit", "radius", "period", "name") or order not in ("asc", "desc"):
        raise CliError("ERR ARG")
    limit = parse_int(args["limit"], 1, 1000) if "limit" in args else len(selected)
    compare = lambda a, b: _compare(a, b, sort_key, order == "desc")
    selected.sort(key=cmp_to_key(compare))
    selected = selected[:limit]
    lines = ["COUNT " + str(len(selected))]
    for entity in selected:
        lines.append(entity_line(entity))
    return lines


def leaderboard_command(registry, args):
    """Run LEADERBOARD with descending metric and ascending-id tie breaks."""
    selected = _select(registry, args, {"metric", "top", "kind", "parent"})
    metric = args.get("metric")
    if metric not in ("radius", "orbit", "period"):
        raise CliError("ERR ARG")
    top = parse_int(args["top"], 1, 100) if "top" in args else 5
    selected.sort(key=cmp_to_key(lambda a, b: _compare(a, b, metric, True)))
    values = [metric_value(entity, metric) for entity in selected]
    shown = selected[:top]
    lines = ["COUNT " + str(len(shown))]
    for rank, entity in enumerate(shown, 1):
        lines.append(
            "RANK " + str(rank) + " id=" + entity.ident + " name=" + entity.name
            + " " + metric + "=" + str(metric_value(entity, metric))
        )
    lines.append(stats_line(metric, compute_stats(values)))
    return lines
