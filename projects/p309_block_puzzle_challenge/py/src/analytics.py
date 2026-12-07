"""Aggregate statistics over finished games using integer arithmetic only."""

from ranking import ranked_entries


def sorted_scores(state):
    values = []
    for entry in state.leaderboard:
        values.append(entry["score"])
    values.sort()
    return values


def mean_score(scores):
    if len(scores) == 0:
        return 0
    total = 0
    for value in scores:
        total += value
    return total // len(scores)


def median_score(scores):
    count = len(scores)
    if count == 0:
        return 0
    if count % 2 == 1:
        return scores[count // 2]
    left = scores[count // 2 - 1]
    right = scores[count // 2]
    return (left + right) // 2


def cmd_stats(state, args):
    if len(args) != 0:
        return ["ERR ARGS"]
    scores = sorted_scores(state)
    games = len(scores)
    total = 0
    for value in scores:
        total += value
    best = scores[games - 1] if games > 0 else 0
    worst = scores[0] if games > 0 else 0
    mean = mean_score(scores)
    median = median_score(scores)
    return [
        "STATS games=%d total=%d best=%d worst=%d mean=%d median=%d"
        % (games, total, best, worst, mean, median)
    ]
