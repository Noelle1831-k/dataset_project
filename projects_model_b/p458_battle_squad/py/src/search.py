"""Predicate filtering, multi-key sorting, and roster projection."""
from lexer import LexError, decode_int, decode_role, require_keys
from metrics import format_unit

SORT_KEYS = ("id", "power", "stamina", "cost")


def _sort_value(unit, key):
    if key == "power":
        return unit.power
    if key == "stamina":
        return unit.stamina
    if key == "cost":
        return unit.cost
    return unit.id


def parse_roster_query(fields):
    """Validate roster filters and return normalized query options."""
    require_keys(
        fields,
        ("role", "active", "min_power", "max_power", "sort", "order", "limit"),
    )
    query = {
        "role": None,
        "active": None,
        "min_power": 0,
        "max_power": 999,
        "sort": "id",
        "order": "asc",
        "limit": 100,
    }
    if "role" in fields:
        query["role"] = decode_role(fields)
    if "active" in fields:
        query["active"] = decode_int(fields, "active", 0, 1)
    if "min_power" in fields:
        query["min_power"] = decode_int(fields, "min_power", 0, 999)
    if "max_power" in fields:
        query["max_power"] = decode_int(fields, "max_power", 0, 999)
    if query["min_power"] > query["max_power"]:
        raise LexError("VALUE")
    if "sort" in fields:
        sort = fields["sort"].lower()
        if sort not in SORT_KEYS:
            raise LexError("VALUE")
        query["sort"] = sort
    if "order" in fields:
        order = fields["order"].lower()
        if order not in ("asc", "desc"):
            raise LexError("VALUE")
        query["order"] = order
    if "limit" in fields:
        query["limit"] = decode_int(fields, "limit", 1, 100)
    return query


def run_roster(units, fields):
    """Filter units, apply deterministic sorting, and render lines."""
    query = parse_roster_query(fields)
    selected = []
    for unit in units:
        if query["role"] is not None and unit.role != query["role"]:
            continue
        if query["active"] is not None and unit.active != query["active"]:
            continue
        if unit.power < query["min_power"] or unit.power > query["max_power"]:
            continue
        selected.append(unit)
    selected.sort(key=lambda unit: unit.id)
    if query["sort"] != "id":
        key = query["sort"]
        selected.sort(
            key=lambda unit: _sort_value(unit, key),
            reverse=query["order"] == "desc",
        )
    elif query["order"] == "desc":
        selected.sort(key=lambda unit: unit.id, reverse=True)
    selected = selected[: query["limit"]]
    total = sum(unit.power for unit in selected)
    lines = [f"ROSTER count={len(selected)} total_power={total}"]
    lines.extend(format_unit(unit) for unit in selected)
    return lines
