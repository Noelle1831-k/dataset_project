"""Filtering, listing and predicate matching over stored units."""


def sort_by_id(units):
    return sorted(units, key=lambda u: u.uid)


def filter_kind(units, kind):
    out = []
    for unit in units:
        if unit.kind == kind:
            out.append(unit)
    return out


def filter_live(units):
    out = []
    for unit in units:
        if unit.is_live():
            out.append(unit)
    return out


def filter_active(units):
    out = []
    for unit in units:
        if unit.status == "ACTIVE":
            out.append(unit)
    return out


def filter_power_at_least(units, floor):
    out = []
    for unit in units:
        if unit.power >= floor:
            out.append(unit)
    return out


def format_unit(unit):
    return "UNIT %s %s %s %d %d %s" % (
        unit.uid,
        unit.name,
        unit.kind,
        unit.power,
        unit.cost,
        unit.status,
    )


def op_list(store, args):
    if len(args) > 1:
        return ["ERR ARG"]
    kind = None
    if len(args) == 1:
        kind = args[0]
        if kind not in ("INF", "ARM", "AIR", "SEA"):
            return ["ERR ARG"]
    rows = [store.units[uid] for uid in store.ids()]
    rows = filter_live(rows)
    if kind is not None:
        rows = filter_kind(rows, kind)
    rows = sort_by_id(rows)
    if not rows:
        return ["EMPTY"]
    lines = []
    for unit in rows:
        lines.append(format_unit(unit))
    return lines


def op_query(store, args):
    if len(args) != 1:
        return ["ERR ARG"]
    unit = store.get(args[0])
    if unit is None:
        return ["ERR NOENT"]
    return [format_unit(unit)]
