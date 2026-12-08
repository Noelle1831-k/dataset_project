"""Predicate filtering, multi-key ordering, and bounded front-line listings."""
from domain import type_valid, status_valid, GARRISON, MARCHING, FORTIFIED, ENGAGED
from lexer import parse_int, require_keys, valid_sector

FILTER_KEYS = ("type", "status", "sector", "min_power", "sort", "order", "limit")
SORT_KEYS = ("id", "power", "upkeep")


def select_units(registry, parsed):
    """Validate FRONT options and return matching units plus an error code."""
    if require_keys(parsed, (), FILTER_KEYS):
        return None, "SYNTAX"
    args = parsed.args
    kind = args.get("type")
    status = args.get("status")
    sector = args.get("sector")
    if kind is not None and not type_valid(kind.lower()):
        return None, "UNKNOWN_TYPE"
    if status is not None and not status_valid(status.lower()):
        return None, "BAD_ARG"
    if sector is not None and not valid_sector(sector):
        return None, "BAD_ARG"
    minimum = 0
    if "min_power" in args:
        minimum, err = parse_int(args["min_power"], 0, 9999)
        if err:
            return None, err
    sort_key = args.get("sort", "id").lower()
    order = args.get("order", "asc").lower()
    if sort_key not in SORT_KEYS or order not in ("asc", "desc"):
        return None, "BAD_ARG"
    limit = 1000
    if "limit" in args:
        limit, err = parse_int(args["limit"], 1, 1000)
        if err:
            return None, err
    units = []
    for unit in registry.all():
        if kind is not None and unit.kind != kind.lower():
            continue
        if status is not None and unit.status != status.lower():
            continue
        if sector is not None and unit.sector != sector:
            continue
        if unit.power < minimum:
            continue
        units.append(unit)
    units.sort(key=lambda item: item.uid)
    if sort_key != "id":
        units.sort(key=lambda item: getattr(item, sort_key), reverse=(order == "desc"))
    elif order == "desc":
        units.sort(key=lambda item: item.uid, reverse=True)
    return units[:limit], ""


def render_front(units):
    """Emit canonical UNIT records followed by a summary count line."""
    lines = []
    for unit in units:
        lines.append(unit.line())
    lines.append(f"OK FRONT count={len(units)}")
    return lines
