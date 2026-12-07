"""Itinerary enumeration, integer scoring, PLAN selection and top-K ranking."""

from parser import parse_int, parse_pref, valid_name

WEIGHTS = {"FAST": (1000, 1), "CHEAP": (1, 1000), "BAL": (100, 10)}


def eff_mins(leg):
    """Traffic-adjusted minutes, exact integer floor on non-negative values."""
    return (leg["mins"] * (10000 + leg["traffic"])) // 10000


def build_routes(store, src, dst, budget):
    """Enumerate direct legs and pairs of legs meeting at one transfer node."""
    routes = []
    for first in store.all_sorted():
        if first["src"] != src:
            continue
        if first["dst"] == dst:
            if first["cost"] <= budget:
                routes.append([first])
            continue
        if first["dst"] == src:
            continue
        for second in store.all_sorted():
            if second["id"] == first["id"]:
                continue
            if second["src"] != first["dst"]:
                continue
            if second["dst"] != dst:
                continue
            if first["cost"] + second["cost"] <= budget:
                routes.append([first, second])
    return routes


def evaluate(route, pref):
    """Fold a route into totals, integer score, node path and leg id path."""
    mins = 0
    cost = 0
    nodes = route[0]["src"]
    ids = []
    for leg in route:
        mins += eff_mins(leg)
        cost += leg["cost"]
        nodes += ">" + leg["dst"]
        ids.append(leg["id"])
    weight_min, weight_cost = WEIGHTS[pref]
    score = weight_min * mins + weight_cost * (cost // 100)
    return {
        "mins": mins,
        "cost": cost,
        "score": score,
        "path": nodes,
        "ids": ",".join(ids),
    }


def ranked(store, src, dst, budget, pref):
    items = []
    for route in build_routes(store, src, dst, budget):
        items.append(evaluate(route, pref))
    items.sort(key=lambda item: (item["score"], item["mins"], item["cost"], item["path"]))
    return items


def check_budget(token):
    value = parse_int(token)
    if value is None:
        return None, "ERR SYNTAX"
    if value < 0 or value > 100000000:
        return None, "ERR RANGE"
    return value, None


def cmd_plan(store, args):
    if len(args) != 4:
        return ["ERR ARGS"]
    src, dst, budget_token, pref_token = args
    if not valid_name(src) or not valid_name(dst):
        return ["ERR SYNTAX"]
    if src == dst:
        return ["ERR RANGE"]
    budget, code = check_budget(budget_token)
    if code is not None:
        return [code]
    pref = parse_pref(pref_token)
    if pref is None:
        return ["ERR SYNTAX"]
    items = ranked(store, src, dst, budget, pref)
    if len(items) == 0:
        return ["ERR NO_ROUTE"]
    best = items[0]
    return [
        "OK "
        + str(best["mins"])
        + " "
        + str(best["cost"])
        + " "
        + str(best["score"])
        + " "
        + best["path"]
        + " "
        + best["ids"]
    ]


def cmd_rank(store, args):
    if len(args) != 5:
        return ["ERR ARGS"]
    src, dst, budget_token, pref_token, k_token = args
    if not valid_name(src) or not valid_name(dst):
        return ["ERR SYNTAX"]
    if src == dst:
        return ["ERR RANGE"]
    budget, code = check_budget(budget_token)
    if code is not None:
        return [code]
    pref = parse_pref(pref_token)
    if pref is None:
        return ["ERR SYNTAX"]
    k, code = check_budget(k_token)
    if code is not None:
        return [code]
    if k < 1 or k > 10:
        return ["ERR RANGE"]
    items = ranked(store, src, dst, budget, pref)
    if len(items) == 0:
        return ["ERR NO_ROUTE"]
    chosen = items[:k]
    lines = ["OK " + str(len(chosen))]
    for index in range(len(chosen)):
        item = chosen[index]
        lines.append(
            str(index + 1)
            + " "
            + str(item["mins"])
            + " "
            + str(item["cost"])
            + " "
            + str(item["score"])
            + " "
            + item["path"]
            + " "
            + item["ids"]
        )
    return lines
