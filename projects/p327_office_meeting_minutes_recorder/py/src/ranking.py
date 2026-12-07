"""Deterministic scoring and top-K ranking."""

import store


def meeting_score(meeting):
    weight_sum = store.attendee_total(meeting)
    minutes, duration = store.note_totals(meeting)
    return weight_sum * 100 + minutes * 10 + duration


def rank_row(meeting):
    return {
        "id": meeting["id"],
        "date": meeting["date"],
        "score": meeting_score(meeting),
    }


def rank_rows(catalog):
    rows = []
    for meeting in catalog["meetings"]:
        rows.append(rank_row(meeting))
    rows.sort(key=lambda row: (-row["score"], row["date"], row["id"]))
    return rows


def top_meetings(catalog, limit):
    rows = rank_rows(catalog)
    if limit <= 0:
        return []
    return rows[:limit]
