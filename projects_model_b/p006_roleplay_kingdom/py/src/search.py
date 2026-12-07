"""Predicate scanning, deterministic ordering and bounded leaderboards."""
from domain import power_of
from lexer import LexError, expect_keys, parse_uint

RANGE_KEYS = ("min_gold", "max_gold", "min_food", "max_food",
              "min_troops", "max_troops", "min_power", "max_power")
SORT_KEYS = ("id", "name", "gold", "food", "troops", "power", "stability")
METRICS = ("gold", "food", "troops", "power", "stability")


def _value(kingdom, key):
    if key == "id":
        return kingdom.kid
    if key == "name":
        return kingdom.name
    if key == "power":
        return power_of(kingdom)
    return getattr(kingdom, key)


def _limit(params):
    raw = params.get("limit", "10")
    value = parse_uint(raw)
    if not 1 <= value <= 50:
        raise LexError("BAD_ARG")
    return value


def _range_value(params, key):
    if key not in params:
        return None
    return parse_uint(params[key])


def filter_rows(registry, params):
    """Apply inclusive resource ranges, sort and truncate."""
    expect_keys(params, ("mode",), RANGE_KEYS + ("sort", "order", "limit"))
    sort_key = params.get("sort", "id")
    order = params.get("order", "asc")
    if sort_key not in SORT_KEYS or order not in ("asc", "desc"):
        raise LexError("BAD_ARG")
    limit = _limit(params)
    bounds = {key: _range_value(params, key) for key in RANGE_KEYS}
    for low, high in (("min_gold", "max_gold"), ("min_food", "max_food"),
                      ("min_troops", "max_troops"), ("min_power", "max_power")):
        if bounds[low] is not None and bounds[high] is not None and bounds[low] > bounds[high]:
            raise LexError("BAD_ARG")
    rows = []
    for kingdom in registry.all():
        score = power_of(kingdom)
        checks = (("min_gold", kingdom.gold, True), ("max_gold", kingdom.gold, False),
                  ("min_food", kingdom.food, True), ("max_food", kingdom.food, False),
                  ("min_troops", kingdom.troops, True), ("max_troops", kingdom.troops, False),
                  ("min_power", score, True), ("max_power", score, False))
        if all(bounds[key] is None or (value >= bounds[key] if low else value <= bounds[key])
               for key, value, low in checks):
            rows.append(kingdom)
    rows.sort(key=lambda k: k.kid)
    rows.sort(key=lambda k: _value(k, sort_key), reverse=order == "desc")
    lines = [f"FILTER count={len(rows)}"]
    lines.extend(format_row(k) for k in rows[:limit])
    return lines


def leaderboard_rows(registry, params):
    """Rank by one metric descending with id tie-break ascending."""
    expect_keys(params, ("mode", "metric"), ("limit",))
    metric = params["metric"]
    if metric not in METRICS:
        raise LexError("BAD_ARG")
    limit = _limit(params)
    rows = sorted(registry.all(), key=lambda k: k.kid)
    rows.sort(key=lambda k: _value(k, metric), reverse=True)
    lines = [f"LEADERBOARD metric={metric} count={len(rows)}"]
    lines.extend(format_row(k) for k in rows[:limit])
    return lines


def report_lines(registry, params):
    """Render a complete kingdom report."""
    expect_keys(params, ("mode", "id"))
    kid = params["id"]
    kingdom = registry.get(kid)
    if kingdom is None:
        raise LexError("NOT_FOUND")
    allies, wars = registry.relation_counts(kid)
    return [f"REPORT id={kingdom.kid} name={kingdom.name} gold={kingdom.gold} "
            f"food={kingdom.food} troops={kingdom.troops} pop={kingdom.pop} "
            f"stability={kingdom.stability} power={power_of(kingdom)} "
            f"farm={kingdom.farm} barracks={kingdom.barracks} market={kingdom.market} "
            f"wall={kingdom.wall} allies={allies} wars={wars}"]


def format_row(kingdom):
    """Canonical one-line ranking row."""
    return (f"ROW id={kingdom.kid} name={kingdom.name} gold={kingdom.gold} "
            f"food={kingdom.food} troops={kingdom.troops} pop={kingdom.pop} "
            f"stability={kingdom.stability} power={power_of(kingdom)}")
