"""Integer-only aggregate report over the whole trip container."""

from store import count_of, status_counts, duration_of, is_flagged


def median_of(values):
    """values must already be sorted ascending; empty list yields 0."""
    size = len(values)
    if size == 0:
        return 0
    mid = size // 2
    if size % 2 == 1:
        return values[mid]
    return (values[mid - 1] + values[mid]) // 2


def outlier_count(store, median):
    """Trips whose spend exceeds twice the median (and is non-zero)."""
    total = 0
    for trip in store["trips"]:
        if trip["budget"] > 0 and trip["budget"] > 2 * median:
            total += 1
    return total


def favorite_activity(store):
    """Most logged activity; lexicographic name breaks count ties."""
    tally = {}
    for trip in store["trips"]:
        for act in trip["acts"]:
            tally[act] = tally.get(act, 0) + 1
    best_name = "-"
    best_count = 0
    for name in sorted(tally.keys()):
        cnt = tally[name]
        if cnt > best_count:
            best_count = cnt
            best_name = name
    return best_name, best_count


def build_stats(store):
    total = count_of(store)
    tally = status_counts(store)
    budgets = sorted(trip["budget"] for trip in store["trips"])
    budget_sum = sum(budgets)
    median = median_of(budgets)
    scores = [trip["score"] for trip in store["trips"]]
    score_sum = sum(scores)
    max_score = max(scores) if scores else 0
    if total == 0:
        avg_budget = 0
        avg_score = 0
    else:
        avg_budget = budget_sum // total
        avg_score = score_sum // total
    duration = 0
    flagged = 0
    for trip in store["trips"]:
        duration += duration_of(trip)
        if is_flagged(trip):
            flagged += 1
    fav_name, fav_count = favorite_activity(store)
    return [
        f"TOTAL {total}",
        f"PAST {tally['PAST']}",
        f"FUTURE {tally['FUTURE']}",
        f"ACTIVE {tally['ACTIVE']}",
        f"BUDGET {budget_sum}",
        f"AVGBUDGET {avg_budget}",
        f"MEDIANBUDGET {median}",
        f"MAXSCORE {max_score}",
        f"AVGSCORE {avg_score}",
        f"DURATION {duration}",
        f"FLAGGED {flagged}",
        f"OUTLIERS {outlier_count(store, median)}",
        f"FAVACT {fav_name} {fav_count}",
    ]
