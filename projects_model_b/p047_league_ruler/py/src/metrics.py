"""Aggregate statistical rollups and canonical report rendering."""

from lexer import fail
from search import ranked_teams, team_position


def median_points(teams):
    """Return the exact integer median of club point totals."""
    values = sorted(team.points for team in teams)
    count = len(values)
    if count == 0:
        return 0
    middle = count // 2
    if count % 2 == 1:
        return values[middle]
    return (values[middle - 1] + values[middle]) // 2


def league_report(registry):
    """Build the league-wide report line."""
    teams = list(registry.teams.values())
    count = len(teams)
    total_rating = sum(team.rating for team in teams)
    avg_rating = total_rating // count if count else 0
    ranked = ranked_teams(registry)
    leader = ranked[0].team_id if ranked else "NONE"
    max_points = ranked[0].points if ranked else 0
    return "REPORT teams={} contracts={} matches={} goals={} avg_rating={} median_points={} leader={} max_points={}".format(
        count,
        registry.contract_count(),
        registry.matches,
        registry.goals,
        avg_rating,
        median_points(teams),
        leader,
        max_points,
    )


def team_report(registry, team_id):
    """Build a detailed club report followed by sorted contract lines."""
    team = registry.get_team(team_id)
    if team is None:
        fail("NOT_FOUND", "team")
    lines = [
        "TEAM id={} name={} budget={} rating={} played={} wins={} draws={} losses={} gf={} ga={} gd={} points={} pos={} players={} payroll={}".format(
            team.team_id,
            team.name,
            team.budget,
            team.rating,
            team.played,
            team.wins,
            team.draws,
            team.losses,
            team.goals_for,
            team.goals_against,
            team.goal_diff(),
            team.points,
            team_position(registry, team.team_id),
            team.players,
            team.payroll,
        )
    ]
    for contract in registry.contracts_for_team(team.team_id):
        lines.append(
            "PLAYER name={} salary={} impact={}".format(
                contract.player_id, contract.salary, contract.impact
            )
        )
    return lines
