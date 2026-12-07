"""Predicate filtering, deterministic ranking and top-K selection."""

from domain import MAX_TEAMS, score_tuple


def ranked_teams(registry):
    """Return all clubs in league order."""
    return sorted(registry.teams.values(), key=score_tuple)


def filter_teams(registry, min_points, max_budget):
    """Render clubs within the requested points and budget window."""
    rows = [
        team
        for team in ranked_teams(registry)
        if team.points >= min_points and team.budget <= max_budget
    ]
    lines = ["FILTER count={}".format(len(rows))]
    for team in rows:
        lines.append(
            "TEAM id={} points={} gd={} budget={}".format(
                team.team_id, team.points, team.goal_diff(), team.budget
            )
        )
    return lines


def leaderboard(registry, limit):
    """Render the top K clubs with one-based positions."""
    rows = ranked_teams(registry)[: min(limit, MAX_TEAMS)]
    lines = ["LEADERBOARD count={}".format(len(rows))]
    for index, team in enumerate(rows, start=1):
        lines.append(
            "RANK pos={} id={} points={} gd={}".format(
                index, team.team_id, team.points, team.goal_diff()
            )
        )
    return lines


def team_position(registry, team_id):
    """Return a one-based league position, or zero when absent."""
    rows = ranked_teams(registry)
    for index, team in enumerate(rows, start=1):
        if team.team_id == team_id:
            return index
    return 0
