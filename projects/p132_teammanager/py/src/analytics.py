"""Aggregate club statistics using integer-only means."""

import store


def cmd_stats(state, tokens):
    if len(tokens) != 1:
        return ["ERR ARG"]
    players = state["players"]
    count = len(players)
    skill_total = 0
    fatigue_total = 0
    skill_max = 0
    for player in players:
        skill_total += player["skill"]
        fatigue_total += player["fatigue"]
        if player["skill"] > skill_max:
            skill_max = player["skill"]
    skill_avg = 0
    fatigue_avg = 0
    if count > 0:
        skill_avg = skill_total // count
        fatigue_avg = fatigue_total // count
    lines = [
        "STATS tick=%d budget=%d players=%d points=%d"
        % (state["tick"], state["budget"], count, state["points"]),
        "STATS skill total=%d avg=%d max=%d power=%d fatigue_avg=%d"
        % (skill_total, skill_avg, skill_max, store.team_power(state), fatigue_avg),
        "STATS roles gk=%d def=%d mid=%d fwd=%d"
        % (
            store.role_count(state, "gk"),
            store.role_count(state, "def"),
            store.role_count(state, "mid"),
            store.role_count(state, "fwd"),
        ),
    ]
    lines.append("END STATS")
    return lines
