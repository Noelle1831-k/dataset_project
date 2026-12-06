"""Deterministic multi-key club ranking with explicit tie-breaking."""

from store import team_points, team_power


def ranking_rows(state, sport, limit):
    candidates = []
    for team in state["teams"]:
        if sport != "ALL" and team["sport"] != sport:
            continue
        candidates.append({
            "team": team,
            "points": team_points(team),
            "power": team_power(state, team),
        })

    candidates.sort(
        key=lambda row: (
            -row["points"],
            -row["team"]["wins"],
            -row["power"],
            row["team"]["id"],
        )
    )
    selected = []
    index = 0
    while index < len(candidates) and index < limit:
        row = candidates[index]
        selected.append({
            "position": index + 1,
            "team": row["team"],
            "points": row["points"],
            "power": row["power"],
        })
        index += 1
    return selected
