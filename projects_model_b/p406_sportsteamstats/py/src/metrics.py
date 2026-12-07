"""Exact statistical rollups and canonical output formatting."""

from domain import (accuracy_bp, grade_for, insight_for, score_totals, totals_for,
                    trend_for)


def aggregate(team):
    """Compute the complete integer aggregate for one team."""
    games = team.games
    count = len(games)
    goals, assists, shots, possession = totals_for(games)
    data = {
        "id": team.team_id,
        "name": team.name,
        "games": count,
        "goals": goals,
        "assists": assists,
        "shots": shots,
        "accuracy": accuracy_bp(goals, shots),
    }
    data["possession_avg"] = possession // count if count else 0
    data["goals_avg"] = 100 * goals // count if count else 0
    data["assists_avg"] = 100 * assists // count if count else 0
    data["shots_avg"] = 100 * shots // count if count else 0
    data["score"] = score_totals(games, (goals, assists, shots, possession))
    data["grade"] = grade_for(data["score"])
    data["trend"] = trend_for(games)
    data["insight"] = insight_for(games, data["accuracy"],
                                  data["possession_avg"], data["goals_avg"])
    return data


def render_team(agg):
    """Render a detailed one-line team report."""
    values = ("TEAM id=" + agg["id"] + " name=" + agg["name"] +
              " games=" + str(agg["games"]) + " goals=" + str(agg["goals"]) +
              " assists=" + str(agg["assists"]) + " shots=" + str(agg["shots"]) +
              " possession_avg=" + str(agg["possession_avg"]) +
              " goals_avg=" + str(agg["goals_avg"]) +
              " assists_avg=" + str(agg["assists_avg"]) +
              " shots_avg=" + str(agg["shots_avg"]) +
              " accuracy_bp=" + str(agg["accuracy"]) +
              " score=" + str(agg["score"]) + " grade=" + agg["grade"] +
              " trend=" + agg["trend"] + " insight=" + agg["insight"])
    return values


def render_all(registry):
    """Render a compact report for every registered team."""
    teams = registry.all_teams()
    lines = ["REPORT teams=" + str(len(teams))]
    for team in teams:
        data = aggregate(team)
        lines.append("TEAM id=" + data["id"] + " name=" + data["name"] +
                     " games=" + str(data["games"]) + " score=" +
                     str(data["score"]) + " grade=" + data["grade"])
    return lines


def render_rank(metric, rows):
    """Format the ordered leaderboard rows."""
    lines = ["RANK metric=" + metric + " count=" + str(len(rows))]
    index = 1
    for row in rows:
        lines.append("RANK rank=" + str(index) + " team=" + str(row["id"]) +
                     " value=" + str(row["value"]) + " score=" +
                     str(row["score"]) + " games=" + str(row["games"]) +
                     " grade=" + str(row["grade"]))
        index += 1
    return lines
