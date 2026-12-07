"""Predicate filtering, multi-key ordering, and top-K leaderboards."""

import metrics

METRICS = {
    "score": "score",
    "goals": "goals",
    "assists": "assists",
    "shots": "shots",
    "possession": "possession_avg",
    "accuracy": "accuracy",
}


def rank_teams(registry, metric, top, min_games, min_possession):
    """Return filtered aggregate rows ordered by metric, score, then ID."""
    rows = []
    for team in registry.all_teams():
        data = metrics.aggregate(team)
        if data["games"] < min_games:
            continue
        if data["possession_avg"] < min_possession:
            continue
        row = dict(data)
        row["value"] = data[METRICS[metric]]
        rows.append(row)
    rows.sort(key=lambda row: (-row["value"], -row["score"], row["id"]))
    return rows[:top]


def filter_summary(rows):
    """Provide a compact count summary for callers and diagnostics."""
    return {"count": len(rows), "games": sum(row["games"] for row in rows)}
