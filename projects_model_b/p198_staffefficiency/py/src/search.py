"""Predicate filtering, deterministic ordering and bounded leaderboards."""

from domain import ROLES, efficiency
from lexer import parse_int, parse_kv


def _order_key(order):
    """Build a stable multi-key sort function for each supported order."""
    if order == "eff":
        return lambda item: (-efficiency(item), item.ident)
    if order == "skill":
        return lambda item: (-item.skill, -efficiency(item), item.ident)
    if order == "morale":
        return lambda item: (-item.morale, -efficiency(item), item.ident)
    return lambda item: item.ident


def parse_filter(args):
    """Validate four key=value filter arguments and return (params, error)."""
    if len(args) != 4:
        return None, "ERR SYNTAX"
    values = parse_kv(args, {"role", "min_eff", "order", "limit"})
    if values is None or set(values) != {"role", "min_eff", "order", "limit"}:
        return None, "ERR SYNTAX"
    role = values["role"]
    if role != "*" and role not in ROLES:
        return None, "ERR ROLE"
    minimum = parse_int(values["min_eff"], 0, 10000)
    if minimum is None:
        return None, "ERR RANGE"
    limit = parse_int(values["limit"], 1, 50)
    if limit is None:
        return None, "ERR RANGE"
    if values["order"] not in ("eff", "skill", "morale", "id"):
        return None, "ERR ARG"
    return (role, minimum, values["order"], limit), None


def filter_employees(registry, args):
    """Return a formatted ranked listing or a single ERR line."""
    params, error = parse_filter(args)
    if error is not None:
        return [error]
    role, minimum, order, limit = params
    rows = []
    for item in registry.all():
        if role != "*" and item.role != role:
            continue
        if efficiency(item) < minimum:
            continue
        rows.append(item)
    rows.sort(key=_order_key(order))
    rows = rows[:limit]
    lines = ["LIST count={}".format(len(rows))]
    for index, item in enumerate(rows, start=1):
        lines.append("ITEM rank={} id={} role={} eff={}".format(
            index, item.ident, item.role, efficiency(item)))
    return lines
