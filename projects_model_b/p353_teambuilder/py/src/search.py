"""Predicate filtering, comparator sorting and top-K leaderboards."""
from functools import cmp_to_key
from lexer import decode_choice, decode_ident, decode_int, ensure_keys
from domain import (METRICS, ROLES, SORTS, DomainError, team_rating)
from metrics import (calculate_statistics, format_athlete_row,
                     format_filter_header, format_rank_header, format_rank_row)


def _parse_filter(args):
    ensure_keys(args, {"team", "role", "min_skill", "sort", "order", "limit"})
    team_id = decode_ident(args, "team", required=False, default="")
    role = decode_choice(args, "role", ROLES, default=None, required=False)
    min_skill = decode_int(args, "min_skill", default=0, low=0, high=100)
    sort_key = decode_choice(args, "sort", SORTS, default="skill", required=False)
    order = decode_choice(args, "order", ("asc", "desc"), default="desc", required=False)
    limit = decode_int(args, "limit", default=10, low=1, high=100)
    return team_id, role, min_skill, sort_key, order, limit


def _compare_athletes(left, right, sort_key, order):
    if sort_key == "id":
        a = left["id"]
        b = right["id"]
        primary = (a > b) - (a < b)
    else:
        a = left[sort_key]
        b = right[sort_key]
        primary = (a > b) - (a < b)
    if order == "desc":
        primary = -primary
    if primary:
        return primary
    a = left["id"]
    b = right["id"]
    return (a > b) - (a < b)


def filter_athletes(registry, args):
    """Filter the global athlete pool and render sorted result lines."""
    team_id, role, min_skill, sort_key, order, limit = _parse_filter(args)
    if team_id and registry.team(team_id) is None:
        raise DomainError("NOT_FOUND")
    matches = []
    for athlete in registry.all_athletes():
        if team_id and athlete["team"] != team_id:
            continue
        if role is not None and athlete["role"] != role:
            continue
        if athlete["skill"] < min_skill:
            continue
        matches.append(athlete)
    matches.sort(key=cmp_to_key(
        lambda left, right: _compare_athletes(left, right, sort_key, order)))
    selected = matches[:limit]
    lines = [format_filter_header(calculate_statistics([a["skill"] for a in selected]))]
    lines.extend(format_athlete_row(athlete) for athlete in selected)
    return lines


def _metric_value(registry, team, metric):
    if metric == "rating":
        return team_rating(registry.roster(team))
    if metric == "wins":
        return team["wins"]
    if metric == "budget":
        return team["budget"]
    return len(team["roster"])


def leaderboard(registry, args):
    """Rank teams by one metric with deterministic id tie-breaking."""
    ensure_keys(args, {"metric", "order", "limit"})
    metric = decode_choice(args, "metric", METRICS)
    order = decode_choice(args, "order", ("asc", "desc"), default="desc", required=False)
    limit = decode_int(args, "limit", default=10, low=1, high=100)
    entries = [(team, _metric_value(registry, team, metric))
               for team in registry.all_teams()]
    entries.sort(key=cmp_to_key(_rank_compare(order)))
    selected = entries[:limit]
    lines = [format_rank_header(metric, len(selected))]
    for position, entry in enumerate(selected, start=1):
        lines.append(format_rank_row(position, entry[0]["id"], entry[1]))
    return lines


def _rank_compare(order):
    def compare(left, right):
        a = left[1]
        b = right[1]
        primary = (a > b) - (a < b)
        if order == "desc":
            primary = -primary
        if primary:
            return primary
        a = left[0]["id"]
        b = right[0]["id"]
        return (a > b) - (a < b)
    return compare
