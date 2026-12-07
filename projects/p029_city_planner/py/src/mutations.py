"""State transitions: initialize, build, upgrade, demolish and tick advance."""
import analytics
from parser import (COST, MAX_BUDGET, MAX_DIM, MAX_LEVEL, format_err, in_range,
                    join_fields, join_ints, parse_int, parse_type)
from store import (MAX_BUILDINGS, ROAD_CODE, make_city, place_building,
                   remove_building, road_distances)


def do_init(tokens):
    """Create a fresh city; returns (city, output line) or (None, error)."""
    if len(tokens) != 4:
        return None, format_err("ARGS")
    width = parse_int(tokens[0])
    height = parse_int(tokens[1])
    budget = parse_int(tokens[2])
    tax = parse_int(tokens[3])
    if width is None or height is None or budget is None or tax is None:
        return None, format_err("ARGS")
    if not in_range(width, 1, MAX_DIM) or not in_range(height, 1, MAX_DIM):
        return None, format_err("RANGE")
    if not in_range(budget, 0, MAX_BUDGET) or not in_range(tax, 0, 10000):
        return None, format_err("RANGE")
    city = make_city(width, height, budget, tax)
    return city, join_ints("OK", [width, height, budget, tax])


def do_build(city, tokens):
    """Place one building after validating type, footprint, level and funds."""
    if len(tokens) < 3 or len(tokens) > 4:
        return format_err("ARGS")
    btype = parse_type(tokens[0])
    if btype < 0:
        return format_err("TYPE")
    x = parse_int(tokens[1])
    y = parse_int(tokens[2])
    if x is None or y is None:
        return format_err("ARGS")
    level = 1
    if len(tokens) == 4:
        level = parse_int(tokens[3])
        if level is None:
            return format_err("ARGS")
    if not in_range(x, 0, city.w - 1) or not in_range(y, 0, city.h - 1):
        return format_err("RANGE")
    if not in_range(level, 1, MAX_LEVEL):
        return format_err("RANGE")
    if btype == ROAD_CODE and level != 1:
        return format_err("LEVEL")
    if city.cell(x, y) != 0:
        return format_err("OCCUPIED")
    if city.count() >= MAX_BUILDINGS:
        return format_err("CAP")
    cost = COST[btype] * level
    if city.budget < cost:
        return format_err("BUDGET")
    city.budget = city.budget - cost
    item = place_building(city, btype, x, y, level)
    return join_ints("OK", [item["id"], cost, city.budget])


def do_upgrade(city, tokens):
    """Raise an existing non-road building by one level."""
    if len(tokens) != 1:
        return format_err("ARGS")
    bid = parse_int(tokens[0])
    if bid is None:
        return format_err("ARGS")
    item = city.find(bid)
    if item is None:
        return format_err("NOENT")
    if item["type"] == ROAD_CODE or item["level"] >= MAX_LEVEL:
        return format_err("LEVEL")
    next_level = item["level"] + 1
    cost = COST[item["type"]] * next_level
    if city.budget < cost:
        return format_err("BUDGET")
    city.budget = city.budget - cost
    item["level"] = next_level
    return join_ints("OK", [bid, next_level, cost, city.budget])


def do_demolish(city, tokens):
    """Remove a building and refund half of its accumulated construction cost."""
    if len(tokens) != 1:
        return format_err("ARGS")
    bid = parse_int(tokens[0])
    if bid is None:
        return format_err("ARGS")
    item = city.find(bid)
    if item is None:
        return format_err("NOENT")
    refund = COST[item["type"]] * item["level"] // 2
    city.budget = city.budget + refund
    removed = remove_building(city, bid)
    return join_ints("OK", [removed["id"], refund, city.budget])


def format_tick(city, metrics, net):
    parts = ["TICK", city.tick, "POP", metrics["pop"], "JOBS", metrics["jobs"],
             "EMP", metrics["emp"], "HAP", metrics["happy"], "REV", metrics["rev"],
             "UPK", metrics["upk"], "NET", net, "BUDGET", city.budget]
    return join_ints("", parts)[1:]


def do_step(city, tokens):
    """Advance the simulation, settling treasury and totals once per tick."""
    count = 1
    if len(tokens) > 1:
        return format_err("ARGS")
    if len(tokens) == 1:
        count = parse_int(tokens[0])
        if count is None:
            return format_err("ARGS")
        if not in_range(count, 1, 1000):
            return format_err("RANGE")
    line = ""
    for _ in range(count):
        metrics = analytics.metrics(city, road_distances(city))
        net = metrics["rev"] - metrics["upk"]
        city.budget = city.budget + net
        if city.budget < 0:
            city.budget = 0
        city.total_rev = city.total_rev + metrics["rev"]
        city.total_upk = city.total_upk + metrics["upk"]
        city.tick = city.tick + 1
        line = format_tick(city, metrics, net)
    return line
