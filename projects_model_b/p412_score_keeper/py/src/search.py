"""Predicate filtering, multi-key ordering and top-K scoreboards."""

from domain import MAX_SCORE, MAX_TEAMS
from lexer import parse_int

SORT_KEYS = ("name", "score", "ticks")
ORDERS = ("asc", "desc")


def _filter_shape(args):
    allowed = {"min_score", "max_score", "sort", "order", "limit"}
    return set(args).issubset(allowed)


def _order_key(team, sort_key, order):
    if sort_key == "name":
        return team.team
    value = team.score if sort_key == "score" else team.ticks
    if order == "asc":
        return (value, team.team)
    return (-value, team.team)


def run_filter(repository, args):
    """Filter inclusive score bounds and render stable TEAM result lines."""
    if not _filter_shape(args):
        return ["ERR ARG"]
    low = parse_int(args.get("min_score", "0"), 0, MAX_SCORE)
    high = parse_int(args.get("max_score", str(MAX_SCORE)), 0, MAX_SCORE)
    limit = parse_int(args.get("limit", str(MAX_TEAMS)), 0, MAX_TEAMS)
    sort_key = args.get("sort", "name")
    order = args.get("order", "asc")
    if low is None or high is None or limit is None or low > high:
        return ["ERR ARG"]
    if sort_key not in SORT_KEYS or order not in ORDERS:
        return ["ERR ARG"]
    rows = [team for team in repository.all_teams()
            if low <= team.score <= high]
    if sort_key == "name":
        rows.sort(key=lambda team: team.team, reverse=(order == "desc"))
    else:
        rows.sort(key=lambda team: _order_key(team, sort_key, order))
    rows = rows[:limit]
    lines = ["TEAM team=" + team.team + " score=" + str(team.score) +
             " ticks=" + str(team.ticks) + " updates=" + str(team.updates)
             for team in rows]
    lines.append("FILTER count=" + str(len(rows)))
    return lines


def run_leaderboard(repository, args):
    """Rank teams by score, then ticks, then ascending name."""
    if not set(args).issubset({"top"}):
        return ["ERR ARG"]
    top = parse_int(args.get("top", "3"), 1, MAX_TEAMS)
    if top is None:
        return ["ERR ARG"]
    rows = repository.all_teams()
    rows.sort(key=lambda team: (-team.score, -team.ticks, team.team))
    rows = rows[:top]
    lines = []
    rank = 1
    for team in rows:
        lines.append("RANK rank=" + str(rank) + " team=" + team.team +
                     " score=" + str(team.score) + " ticks=" +
                     str(team.ticks))
        rank += 1
    lines.append("LEADERBOARD count=" + str(len(rows)))
    return lines
