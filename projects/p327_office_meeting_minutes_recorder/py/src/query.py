"""Filtering and stable listing of meeting summaries."""

import store


def meeting_row(meeting, score_fn):
    minutes, duration = store.note_totals(meeting)
    return {
        "id": meeting["id"],
        "date": meeting["date"],
        "status": store.status_text(meeting),
        "attendees": len(meeting["attendees"]),
        "notes": len(meeting["notes"]),
        "minutes": minutes,
        "duration": duration,
        "score": score_fn(meeting),
    }


def list_meetings(catalog, scope, score_fn):
    rows = []
    for meeting in catalog["meetings"]:
        status = store.status_text(meeting)
        if scope == "ALL" or scope == status:
            rows.append(meeting_row(meeting, score_fn))
    rows.sort(key=lambda row: (-row["date"], row["id"]))
    return rows


def filter_dates(catalog, date_from, date_to):
    selected = []
    for meeting in catalog["meetings"]:
        if meeting["date"] >= date_from and meeting["date"] <= date_to:
            selected.append(meeting)
    return selected
