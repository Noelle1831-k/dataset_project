"""Aggregate catalogue statistics with floor integer means."""


def theme_tally(store):
    """Frequency table of themes across live records."""
    counts = {}
    for game in store["games"]:
        theme = game["theme"]
        counts[theme] = counts.get(theme, 0) + 1
    return counts


def dominant_theme(counts):
    """Most frequent theme, ties resolved by ascending name."""
    best = ""
    best_count = 0
    for theme in counts:
        count = counts[theme]
        if count > best_count or (count == best_count and theme < best):
            best = theme
            best_count = count
    if best_count == 0:
        return "-"
    return best


def mean_of(values):
    """Floor mean over non-negative integers, zero for an empty sample."""
    total = 0
    for value in values:
        total += value
    if not values:
        return 0
    return total // len(values)


def cmd_stats(store):
    """STATS — catalogue occupancy, counters and integer aggregates."""
    games = store["games"]
    counts = theme_tally(store)
    ratings = []
    complexities = []
    durations = []
    for game in games:
        ratings.append(game["rating"])
        complexities.append(game["cx"])
        durations.append(game["dur"])
    line = (
        "STATS games={} adds={} undos={} themes={} avg_rating={} "
        "avg_cx={} avg_dur={} top={}".format(
            len(games),
            store["adds"],
            store["undos"],
            len(counts),
            mean_of(ratings),
            mean_of(complexities),
            mean_of(durations),
            dominant_theme(counts),
        )
    )
    return [line]
