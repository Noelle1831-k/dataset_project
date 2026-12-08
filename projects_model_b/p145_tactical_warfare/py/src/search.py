"""Predicate filtering, multi-key sorting, and report queries."""

from domain import SIDES, valid_kind, valid_status

SORTS = ("id_asc", "hp_desc", "hp_asc", "atk_desc")


def _only(parsed, allowed):
    return "SYNTAX" if any(key not in allowed for key in parsed.args) else None


def _filtered_units(registry, parsed):
    side = parsed.value("side", "all")
    status = parsed.value("status", "all")
    kind = parsed.value("kind", "all")
    if side != "all" and side not in SIDES:
        return None, "ARG"
    if status != "all" and not valid_status(status):
        return None, "ARG"
    if kind != "all" and not valid_kind(kind):
        return None, "ARG"
    minhp, err = parsed.integer("minhp", default=0, low=0, high=999)
    if err:
        return None, err
    maxhp, err = parsed.integer("maxhp", default=999, low=0, high=999)
    if err:
        return None, err
    if minhp > maxhp:
        return None, "ARG"
    sort = parsed.value("sort", "id_asc")
    if sort not in SORTS:
        return None, "ARG"
    limit, err = parsed.integer("limit", default=100, low=1, high=100)
    if err:
        return None, err
    units = [unit for unit in registry.units.values()
             if (side == "all" or unit.side == side)
             and (status == "all" or unit.status == status)
             and (kind == "all" or unit.kind == kind)
             and minhp <= unit.hp <= maxhp]
    return (units, sort, limit), None


def _sort_key(sort):
    if sort == "hp_desc":
        return lambda unit: (-unit.hp, unit.uid)
    if sort == "hp_asc":
        return lambda unit: (unit.hp, unit.uid)
    if sort == "atk_desc":
        return lambda unit: (-unit.atk, unit.uid)
    return lambda unit: unit.uid


def build_units_report(registry, parsed):
    """Validate query filters, then return stable sorted unit lines."""
    allowed = {"mode", "side", "status", "kind", "minhp", "maxhp", "sort", "limit"}
    if _only(parsed, allowed):
        return None, "SYNTAX"
    data, err = _filtered_units(registry, parsed)
    if err:
        return None, err
    units, sort, limit = data
    units.sort(key=_sort_key(sort))
    if not units:
        return ["EMPTY units"], None
    return [unit.render() for unit in units[:limit]], None


def build_leaderboard(registry, parsed):
    """Rank both armies; score desc then side name asc is the tie-break."""
    if _only(parsed, {"mode", "limit"}):
        return None, "SYNTAX"
    limit, err = parsed.integer("limit", default=2, low=1, high=2)
    if err:
        return None, err
    rows = [registry.score_line(side) for side in SIDES]
    rows.sort(key=lambda row: (-row[1], row[0]))
    lines = [f"SIDE side={row[0]} score={row[1]} kills={row[2]} "
             f"damage={row[3]} active={row[4]}" for row in rows[:limit]]
    return lines, None
