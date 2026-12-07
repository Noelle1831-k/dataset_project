"""Integer-only aggregate statistics over a date range."""

import query


def compute_stats(catalog, date_from, date_to, score_fn):
    selected = query.filter_dates(catalog, date_from, date_to)
    total_score = 0
    closed_count = 0
    attendee_count = 0
    note_count = 0
    minute_count = 0
    for meeting in selected:
        total_score += score_fn(meeting)
        if meeting["closed"]:
            closed_count += 1
        attendee_count += len(meeting["attendees"])
        note_count += len(meeting["notes"])
        for note in meeting["notes"]:
            minute_count += note["minutes"]
    count = len(selected)
    mean_score = total_score // count if count > 0 else 0
    return {
        "count": count,
        "closed": closed_count,
        "attendees": attendee_count,
        "notes": note_count,
        "minutes": minute_count,
        "mean_score": mean_score,
    }
