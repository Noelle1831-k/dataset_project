import ranking


def collect_stats(state):
    total_teams = 0
    total_players = 0
    referees = 0
    played = 0
    for event in state.events:
        total_teams += len(event["team_ids"])
        total_players += event["total_players"]
        if event["referee"] != "":
            referees += 1
        if event["played"]:
            played += 1
    if total_teams > 0:
        average_players = total_players // total_teams
    else:
        average_players = 0
    top_id = ranking.top_played(state)
    return {
        "events": len(state.events),
        "teams": total_teams,
        "players": total_players,
        "referees": referees,
        "played": played,
        "avg_players": average_players,
        "top": top_id,
    }


def print_stats(state):
    stats = collect_stats(state)
    top = "NONE" if stats["top"] == 0 else str(stats["top"])
    print(
        "STATS",
        "events=" + str(stats["events"]),
        "teams=" + str(stats["teams"]),
        "players=" + str(stats["players"]),
        "referees=" + str(stats["referees"]),
        "played=" + str(stats["played"]),
        "avg_players=" + str(stats["avg_players"]),
        "top=" + top,
    )
