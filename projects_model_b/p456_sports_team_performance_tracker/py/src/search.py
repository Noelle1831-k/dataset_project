"""Predicate filtering, metric ordering and deterministic top-K rankings."""

from lexer import TokenError, decode_int, require_args, validate_league
from domain import METRIC_NAMES, metric_value


def _check_metric(value):
    if value not in METRIC_NAMES:
        raise TokenError("ARG", "metric")
    return value


def filter_teams(registry, args):
    allowed = ("metric", "min", "max", "league")
    require_args(args, ("metric", "min"))
    for key in args:
        if key not in allowed:
            raise TokenError("ARG", key)
    metric = _check_metric(args["metric"])
    low = decode_int(args["min"])
    if low is None:
        raise TokenError("ARG", "min")
    high = None
    if "max" in args:
        high = decode_int(args["max"])
        if high is None:
            raise TokenError("ARG", "max")
    if low < 0 or (high is not None and high < 0):
        raise TokenError("RANGE", "bounds")
    league = None
    if "league" in args:
        league = validate_league(args["league"])
    rows = []
    for team in registry.teams.values():
        if league is not None and team.league != league:
            continue
        value = metric_value(team, metric)
        if value >= low and (high is None or value <= high):
            rows.append((team.name, value))
    rows.sort(key=lambda row: (-row[1], row[0]))
    lines = ["FILTER metric=%s count=%d" % (metric, len(rows))]
    for name, value in rows:
        lines.append("FILTERED team=%s value=%d" % (name, value))
    return lines


def leaderboard(registry, args):
    allowed = ("metric", "top")
    require_args(args, allowed)
    for key in args:
        if key not in allowed:
            raise TokenError("ARG", key)
    metric = _check_metric(args["metric"])
    top = decode_int(args["top"])
    if top is None:
        raise TokenError("ARG", "top")
    if top < 1 or top > 20:
        raise TokenError("RANGE", "top")
    rows = []
    for team in registry.teams.values():
        rows.append((team.name, metric_value(team, metric)))
    rows.sort(key=lambda row: (-row[1], row[0]))
    rows = rows[:top]
    lines = ["LEADERBOARD metric=%s count=%d" % (metric, len(rows))]
    for index, row in enumerate(rows, start=1):
        lines.append("RANK pos=%d team=%s value=%d" % (index, row[0], row[1]))
    return lines
