"""Predicate filtering, sorted scans, and top-K event leaderboards."""

import domain


def filter_reservations(registry, event_id, status):
    """Return matching guest identifiers in ascending order."""
    event = registry.get(event_id)
    if event is None:
        return "ERR NOT_FOUND", []
    guests = [guest for guest, value in event["guests"].items() if value == status]
    guests.sort()
    return None, guests


def leaderboard(registry, limit=3):
    """Rank events by confirmed count, fill rate, then identifier."""
    rows = []
    for event in registry.all_events():
        counts = domain.reservation_counts(event)
        fill = domain.rate_bp(counts["yes"], event["capacity"])
        rows.append({
            "id": event["id"],
            "yes": counts["yes"],
            "fill_bp": fill,
        })
    rows.sort(key=lambda row: (-row["yes"], -row["fill_bp"], row["id"]))
    return rows[:limit]
