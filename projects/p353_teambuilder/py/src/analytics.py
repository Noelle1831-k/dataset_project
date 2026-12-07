"""Aggregate statistics and report formatting for the squad."""

from store import roster_count, total_skill, total_spent


def match_summary(state):
    wins = 0
    draws = 0
    losses = 0
    points = 0
    for entry in state["matches"]:
        result = entry[5]
        if result == "WIN":
            wins += 1
        elif result == "DRAW":
            draws += 1
        else:
            losses += 1
        points += entry[6]
    return (wins, draws, losses, points)


def median_skill(state):
    values = sorted(athlete["skill"] for athlete in state["roster"])
    size = len(values)
    if size == 0:
        return 0
    mid = size // 2
    if size % 2 == 1:
        return values[mid]
    return (values[mid - 1] + values[mid]) // 2


def peak_skill(state):
    if not state["roster"]:
        return 0
    values = [athlete["skill"] for athlete in state["roster"]]
    best = values[0]
    for value in values[1:]:
        if value > best:
            best = value
    return best


def stats_line(state):
    count = roster_count(state)
    if count == 0:
        mean = 0
    else:
        mean = total_skill(state) // count
    wins, draws, losses, points = match_summary(state)
    return (
        "STATS budget=%d tick=%d roster=%d wins=%d draws=%d losses=%d "
        "points=%d mean_skill=%d median_skill=%d top_skill=%d spent=%d"
        % (
            state["budget"],
            state["tick"],
            count,
            wins,
            draws,
            losses,
            points,
            mean,
            median_skill(state),
            peak_skill(state),
            total_spent(state),
        )
    )
