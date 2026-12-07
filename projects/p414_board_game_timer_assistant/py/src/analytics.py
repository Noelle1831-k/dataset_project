from ranking import best_player


def median_remaining(state):
    values = sorted(p.remaining for p in state.players)
    count = len(values)
    if count == 0:
        return 0
    middle = count // 2
    if count % 2 == 1:
        return values[middle]
    return (values[middle - 1] + values[middle]) // 2


def format_stats(state):
    total_remaining = sum(p.remaining for p in state.players)
    total_used = sum(p.used for p in state.players)
    mean_remaining = total_remaining // state.count
    low_count = sum(1 for p in state.players if p.remaining <= state.alert_ms)
    maximum = max(p.remaining for p in state.players)
    minimum = min(p.remaining for p in state.players)
    leader = best_player(state)
    return "STATS %d %d %d %d %d %d %d %d" % (
        total_remaining,
        total_used,
        mean_remaining,
        median_remaining(state),
        maximum,
        minimum,
        low_count,
        leader,
    )
