"""Predicate filtering, range scans and multi-key ranking for routes."""
from domain import DomainError
from lexer import (allow_only, has_all, parse_code, parse_int, parse_mode,
                   parse_optional_text)

N_DEFAULT = 10
N_MAX = 100
COST_MAX = 100000000
TIME_MAX = 1000000


def rank_key(route):
    """Leaderboard ordering: best score, then cheapest, then fastest, then id."""
    return (-route.score, route.cost, route.minutes, route.rid)


def cost_key(route):
    """Filter ordering: cheapest, then fastest, then id."""
    return (route.cost, route.minutes, route.rid)


def pick_limit(fields):
    """Decode the shared `n` cap with the 10-item default."""
    return parse_int(fields, "n", 1, N_MAX, N_DEFAULT)


def item_line(route):
    return "id=%s mode=%s cost=%d time=%d score=%d" % (
        route.rid, route.mode, route.cost, route.minutes, route.score)


def apply_plan(engine, fields):
    """PLAN: optimal journeys for one station pair, best score first."""
    allow_only(fields, ("from", "to", "max_cost", "max_time", "n"))
    has_all(fields, ("from", "to"))
    origin = parse_code(fields, "from")
    dest = parse_code(fields, "to")
    max_cost = parse_int(fields, "max_cost", 0, COST_MAX, COST_MAX)
    max_time = parse_int(fields, "max_time", 0, TIME_MAX, TIME_MAX)
    limit = pick_limit(fields)
    picks = []
    for route in engine.reg.all_routes():
        if route.origin != origin or route.dest != dest:
            continue
        if route.cost > max_cost or route.minutes > max_time:
            continue
        picks.append(route)
    if not picks:
        return ["EMPTY PLAN"]
    picks.sort(key=rank_key)
    if len(picks) > limit:
        picks = picks[:limit]
    lines = ["PLAN %d" % len(picks)]
    for index, route in enumerate(picks):
        lines.append("PICK %d %s" % (index + 1, item_line(route)))
    return lines


def apply_filter(engine, fields):
    """FILTER: conjunctive range scan sorted by ascending cost."""
    allow_only(fields, ("from", "to", "mode", "max_cost", "max_time",
                        "min_score", "n"))
    origin = parse_optional_text(fields, "from")
    dest = parse_optional_text(fields, "to")
    mode = parse_mode(fields, "mode", None)
    max_cost = parse_int(fields, "max_cost", 0, COST_MAX, COST_MAX)
    max_time = parse_int(fields, "max_time", 0, TIME_MAX, TIME_MAX)
    min_score = parse_int(fields, "min_score", 0, 1000, 0)
    limit = pick_limit(fields)
    hits = []
    for route in engine.reg.all_routes():
        if origin is not None and route.origin != origin:
            continue
        if dest is not None and route.dest != dest:
            continue
        if mode is not None and route.mode != mode:
            continue
        if route.cost > max_cost or route.minutes > max_time:
            continue
        if route.score < min_score:
            continue
        hits.append(route)
    if not hits:
        return ["EMPTY FILTER"]
    hits.sort(key=cost_key)
    if len(hits) > limit:
        hits = hits[:limit]
    lines = ["FILTER %d" % len(hits)]
    for route in hits:
        lines.append("ITEM " + item_line(route))
    return lines


def apply_leaderboard(engine, fields):
    """LEADERBOARD: top-K route ids by score with stable tie-breaking."""
    allow_only(fields, ("n", "mode", "from", "to"))
    limit = pick_limit(fields)
    mode = parse_mode(fields, "mode", None)
    origin = parse_optional_text(fields, "from")
    dest = parse_optional_text(fields, "to")
    hits = []
    for route in engine.reg.all_routes():
        if mode is not None and route.mode != mode:
            continue
        if origin is not None and route.origin != origin:
            continue
        if dest is not None and route.dest != dest:
            continue
        hits.append(route)
    if not hits:
        return ["EMPTY LEADERBOARD"]
    hits.sort(key=rank_key)
    if len(hits) > limit:
        hits = hits[:limit]
    lines = ["LEADERBOARD %d" % len(hits)]
    for index, route in enumerate(hits):
        lines.append("RANK %d id=%s score=%d cost=%d time=%d" % (
            index + 1, route.rid, route.score, route.cost, route.minutes))
    return lines
