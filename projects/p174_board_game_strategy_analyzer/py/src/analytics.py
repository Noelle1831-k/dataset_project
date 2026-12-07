"""Aggregate statistics and report formatting."""
from ranking import score_of, winrate_bp, median_power, spread


def format_eval(strat):
    return "OK EVAL %d %d %d" % (strat.sid, score_of(strat), winrate_bp(strat))


def format_state(strat):
    return "STATE %d %s %d %d %d %d %d %d" % (
        strat.sid,
        strat.name,
        strat.lane,
        strat.power,
        strat.games,
        strat.wins,
        strat.turns,
        score_of(strat),
    )


def summary(store):
    items = store.ordered()
    total = len(items)
    games = 0
    wins = 0
    powers = []
    for strat in items:
        games += strat.games
        wins += strat.wins
        powers.append(strat.power)
    rate = 0
    if games > 0:
        rate = wins * 10000 // games
    mean = 0
    if total > 0:
        mean = store.total_power() // total
    median = median_power(powers)
    high, low = spread(powers)
    return {
        "total": total,
        "games": games,
        "wins": wins,
        "rate": rate,
        "mean": mean,
        "median": median,
        "high": high,
        "low": low,
    }


def format_stats(store):
    data = summary(store)
    return "STATS %d %d %d %d %d %d %d %d" % (
        data["total"],
        data["games"],
        data["wins"],
        data["rate"],
        data["mean"],
        data["median"],
        data["high"],
        data["low"],
    )



