"""Predicate filtering, deterministic sorting, and row rendering."""

from domain import KINDS, STATUSES
from lexer import parse_choice, parse_integer


def parse_filters(fields):
    """Decode optional FILTER constraints and their ordering defaults."""
    spec = {"status": None, "kind": None, "min_risk": 0, "max_risk": 100,
            "sort": "risk", "order": "desc", "limit": None}
    if "status" in fields:
        value, code = parse_choice(fields["status"], STATUSES)
        if code is not None:
            return None, "BAD_STATUS"
        spec["status"] = value
    if "kind" in fields:
        value, code = parse_choice(fields["kind"], KINDS)
        if code is not None:
            return None, "BAD_KIND"
        spec["kind"] = value
    for key in ("min_risk", "max_risk"):
        if key in fields:
            value, code = parse_integer(fields[key], 0, 100)
            if code is not None:
                return None, code
            spec[key] = value
    if spec["min_risk"] > spec["max_risk"]:
        return None, "BAD_RANGE"
    if "sort" in fields:
        value, code = parse_choice(fields["sort"], ("risk", "id", "name"))
        if code is not None:
            return None, "BAD_SORT"
        spec["sort"] = value
        spec["order"] = "asc" if value != "risk" else "desc"
    if "order" in fields:
        value, code = parse_choice(fields["order"], ("asc", "desc"))
        if code is not None:
            return None, "BAD_ORDER"
        spec["order"] = value
    if "limit" in fields:
        value, code = parse_integer(fields["limit"], 0, 1000)
        if code is not None:
            return None, code
        spec["limit"] = value
    return spec, None


def select_entities(entities, spec):
    """Apply inclusive filters, stable multi-key ordering, and top-K."""
    chosen = []
    for entity in entities:
        if spec["status"] is not None and entity.status != spec["status"]:
            continue
        if spec["kind"] is not None and entity.kind != spec["kind"]:
            continue
        if entity.risk < spec["min_risk"] or entity.risk > spec["max_risk"]:
            continue
        chosen.append(entity)
    descending = spec["order"] == "desc"
    if spec["sort"] == "risk":
        chosen.sort(key=lambda entity: (
            -entity.risk if descending else entity.risk, entity.ident))
    elif spec["sort"] == "name":
        chosen.sort(key=lambda entity: entity.ident)
        chosen.sort(key=lambda entity: entity.name, reverse=descending)
    else:
        chosen.sort(key=lambda entity: entity.ident, reverse=descending)
    if spec["limit"] is not None:
        chosen = chosen[:spec["limit"]]
    return chosen


def render_rows(entities):
    """Render compact canonical FILTER records plus a total line."""
    lines = []
    for entity in entities:
        lines.append("ROW id=%s name=%s kind=%s risk=%d status=%s" % (
            entity.ident, entity.name, entity.kind,
            entity.risk, entity.status))
    lines.append("TOTAL n=%d" % len(entities))
    return lines
