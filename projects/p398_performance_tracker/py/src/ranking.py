"""Deterministic multi-key ranking for athlete leaderboards."""

from store import metric_value


def build_ranking(store, metric):
    """Sort all athletes by value descending, then numeric ID ascending."""
    rows = []
    for athlete in store.all_records():
        rows.append((metric_value(athlete, metric), athlete))
    rows.sort(key=lambda entry: (-entry[0], entry[1].id))
    return rows


def top_records(store, limit, metric):
    """Return at most limit ranking entries using the stable total order."""
    rows = build_ranking(store, metric)
    return rows[:limit]


def rank_of(store, athlete_id, metric):
    """Find the one-based position of an athlete, or zero when absent."""
    rows = build_ranking(store, metric)
    position = 0
    for value, athlete in rows:
        position += 1
        if athlete.id == athlete_id:
            return position
    return 0
