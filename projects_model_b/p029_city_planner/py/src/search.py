"""Predicate filtering, multi-key ordering, and district leaderboards."""

from domain import KIND_PROFILES, building_capacity, building_jobs, building_tax
from lexer import LexError, parse_ident, parse_int
from metrics import (district_score, render_rank, render_row, render_summary)

VALID_MODES = ("summary", "list", "rank")
VALID_SORTS = {
    "list": ("id", "level", "tax", "capacity", "jobs", "district"),
    "rank": ("score", "capacity", "jobs", "tax"),
}


def _choice(fields, key, valid, default):
    if key not in fields:
        return default
    value = fields[key].lower()
    if value not in valid:
        raise LexError("SORT" if key == "sort" else "MODE")
    return value


def _optional_kind(fields):
    if "kind" not in fields:
        return None
    value = fields["kind"].lower()
    if value not in KIND_PROFILES:
        raise LexError("KIND")
    return value


def _matches(building, kind, district):
    return ((kind is None or building.kind == kind)
            and (district is None or building.district == district))


def _sort_rows(rows, key, order):
    reverse = order == "desc"
    if key == "id":
        return sorted(rows, key=lambda item: item.ident, reverse=reverse)
    if key == "district":
        rows = sorted(rows, key=lambda item: item.ident)
        return sorted(rows, key=lambda item: item.district, reverse=reverse)
    primary = {
        "level": lambda item: item.level,
        "tax": building_tax,
        "capacity": building_capacity,
        "jobs": building_jobs,
    }[key]
    rows = sorted(rows, key=lambda item: item.ident)
    return sorted(rows, key=primary, reverse=reverse)


def query_list(registry, fields):
    """Filter the registry, order rows, and format a bounded page."""
    kind = _optional_kind(fields)
    district = parse_ident(fields, "district", required=False)
    if district is not None:
        district = district.lower()
    sort = _choice(fields, "sort", VALID_SORTS["list"], "id")
    order = _choice(fields, "order", ("asc", "desc"), "asc")
    limit = parse_int(fields, "limit", 20, 1, 50)
    rows = [lot for lot in registry.ordered()
            if _matches(lot, kind, district)]
    selected = _sort_rows(rows, sort, order)[:limit]
    lines = [render_row(lot) for lot in selected]
    lines.append("COUNT matched={} shown={}".format(len(rows), len(selected)))
    return lines


def collect_districts(registry):
    """Roll every lot into one verifiable statistics row per district."""
    groups = {}
    for building in registry.ordered():
        row = groups.setdefault(building.district, {
            "district": building.district, "buildings": 0, "capacity": 0,
            "jobs": 0, "tax": 0, "upkeep": 0, "score": 0,
        })
        row["buildings"] += 1
        row["capacity"] += building_capacity(building)
        row["jobs"] += building_jobs(building)
        row["tax"] += building_tax(building)
        row["upkeep"] += KIND_PROFILES[building.kind]["upkeep"] * building.level
        row["score"] = district_score(row)
    return list(groups.values())


def query_rank(registry, fields):
    """Rank districts by an integer productivity score."""
    sort = _choice(fields, "sort", VALID_SORTS["rank"], "score")
    order = _choice(fields, "order", ("asc", "desc"), "desc")
    limit = parse_int(fields, "limit", 10, 1, 50)
    rows = collect_districts(registry)
    rows = sorted(rows, key=lambda item: item["district"])
    rows = sorted(rows, key=lambda item: item[sort], reverse=(order == "desc"))
    selected = rows[:limit]
    lines = [render_rank(index + 1, row)
             for index, row in enumerate(selected)]
    lines.append("COUNT districts={} shown={}".format(len(rows), len(selected)))
    return lines


def run_query(registry, fields):
    """Dispatch the reporting modes without mutating city state."""
    if not registry.active():
        raise LexError("STATE")
    mode = _choice(fields, "mode", VALID_MODES, "summary")
    if mode == "summary":
        for key in ("kind", "district", "sort", "order", "limit"):
            if key in fields:
                raise LexError("SYNTAX")
        return render_summary(registry)
    if mode == "list":
        return query_list(registry, fields)
    return query_rank(registry, fields)
