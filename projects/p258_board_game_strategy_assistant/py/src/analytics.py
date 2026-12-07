from ranking import best_player, sort_players


def integer_average(total, count):
    if count == 0:
        return 0
    if total >= 0:
        return total // count
    return -((-total) // count)


def compute_stats(state):
    players = state.player_list()
    ordered = sort_players(players)
    scores = sorted(player.score for player in players)
    total = sum(scores)
    count = len(players)
    leader = 0
    best = 0
    if count > 0:
        winner = best_player(players)
        leader = winner.pid
        best = winner.score
    median = 0
    if count > 0:
        median = scores[(count - 1) // 2]
    completed = 0
    energy = 0
    for player in players:
        if player.score >= state.target:
            completed += 1
        energy += player.energy
    return {
        "count": count, "target": state.target, "leader": leader,
        "best": best, "sum": total, "avg": integer_average(total, count),
        "median": median, "energy": energy, "completed": completed,
        "ordered": ordered,
    }


def format_stats(stats):
    return "STATS %d %d %d %d %d %d %d %d %d" % (
        stats["count"], stats["target"], stats["leader"], stats["best"],
        stats["sum"], stats["avg"], stats["median"], stats["energy"],
        stats["completed"],
    )
