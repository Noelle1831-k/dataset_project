"""Aggregate statistics, medians and per-day report formatting."""

from mutations import WEATHER_NAMES


def integer_mean(values):
    if len(values) == 0:
        return 0
    total = 0
    for value in values:
        total += value
    return total // len(values)


def median_value(values):
    if len(values) == 0:
        return 0
    ordered = sorted(values)
    middle = len(ordered) // 2
    if len(ordered) % 2 == 1:
        return ordered[middle]
    return (ordered[middle - 1] + ordered[middle]) // 2


def top_genre(counts):
    best = ""
    best_count = 0
    for genre in sorted(counts.keys()):
        current = counts[genre]
        if current > best_count or (current == best_count and best == ""):
            best = genre
            best_count = current
    return best


def format_day(day, metrics):
    name = WEATHER_NAMES[metrics["weather"]]
    return ("DAY " + str(day) + " weather=" + name + " tickets=" + str(metrics["tickets"])
            + " revenue_cents=" + str(metrics["revenue"]) + " delta=" + str(metrics["delta"]))


def stats_lines(state):
    if not state.initialized:
        return ["ERR E_STATE"]
    draws = [booking.draw for booking in state.bookings]
    counts = state.genre_summary()
    average = integer_mean(draws)
    median = median_value(draws)
    minimum = min(draws) if len(draws) > 0 else 0
    maximum = max(draws) if len(draws) > 0 else 0
    genre = top_genre(counts) if len(counts) > 0 else "none"
    return ["STATS bookings=" + str(state.count()) + " budget=" + str(state.budget)
            + " spent=" + str(state.spent) + " revenue_cents=" + str(state.revenue_cents)
            + " tickets=" + str(state.tickets) + " rep=" + str(state.reputation)
            + " day=" + str(state.day) + " price_cents=" + str(state.price_cents)
            + " avg_draw=" + str(average) + " median_draw=" + str(median)
            + " min_draw=" + str(minimum) + " max_draw=" + str(maximum)
            + " genres=" + str(len(counts)) + " top_genre=" + genre]


def mode_state(state):
    if state.count() == 0:
        return "empty"
    if state.budget < 0:
        return "debt"
    return "active"
