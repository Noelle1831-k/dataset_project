"""Predicate filtering, multi-key sorting and top-K leaderboards."""

from domain import metric_value
from lexer import ParseError, check_keys, parse_uint, validate_role, validate_sport

FILTER_SORTS = ("score", "id", "name", "goals", "assists", "saves")
ORDERS = ("asc", "desc")
LEADER_METRICS = ("score", "goals", "assists", "saves")


def _sort_key(player, sort_key, order):
    """Build a primary key plus a stable ascending id tie-breaker."""
    if sort_key == "id":
        value = player.pid
    elif sort_key == "name":
        value = player.name
    else:
        value = metric_value(player, sort_key)
    if order == "desc":
        if isinstance(value, int):
            value = -value
        else:
            value = tuple(-ord(ch) for ch in value)
    return (value, player.pid)


def filter_players(players, args):
    """Apply predicates, deterministic sorting and a bounded output slice."""
    check_keys(args, {"sport", "role", "min_score", "max_score", "sort",
                      "order", "limit"})
    sport = None if "sport" not in args else validate_sport(args["sport"])
    role = None if "role" not in args else validate_role(args["role"])
    minimum = 0 if "min_score" not in args else parse_uint(args["min_score"], 10_000_000)
    maximum = 10_000_000 if "max_score" not in args else parse_uint(args["max_score"], 10_000_000)
    if minimum > maximum:
        raise ParseError("BAD_RANGE")
    sort_key = args.get("sort", "score")
    order = args.get("order", "desc")
    if sort_key not in FILTER_SORTS or order not in ORDERS:
        raise ParseError("BAD_ARG")
    limit = 100 if "limit" not in args else parse_uint(args["limit"], 100)
    matched = []
    for player in players:
        if sport is not None and player.sport != sport:
            continue
        if role is not None and player.role != role:
            continue
        from domain import score_of
        score = score_of(player)
        if score < minimum or score > maximum:
            continue
        matched.append(player)
    matched.sort(key=lambda player: _sort_key(player, sort_key, order))
    shown = matched[:limit]
    return shown, matched


def build_leaderboard(players, args):
    """Rank players by one metric with id-ascending tie resolution."""
    check_keys(args, {"sport", "metric", "limit"})
    sport = None if "sport" not in args else validate_sport(args["sport"])
    metric = args.get("metric", "score")
    if metric not in LEADER_METRICS:
        raise ParseError("BAD_ARG")
    limit = 5 if "limit" not in args else parse_uint(args["limit"], 50)
    pool = [player for player in players
            if sport is None or player.sport == sport]
    pool.sort(key=lambda player: (-metric_value(player, metric), player.pid))
    return pool[:limit], pool, metric
