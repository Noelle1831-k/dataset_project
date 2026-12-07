"""Predicate filtering, deterministic sorting and owner leaderboards."""
from functools import cmp_to_key


def _key(note, sort_key):
    if sort_key == "id":
        return note.note_id
    if sort_key == "version":
        return note.version
    return note.words


def _compare(left, right, sort_key, order):
    a, b = _key(left, sort_key), _key(right, sort_key)
    if a != b:
        result = -1 if a < b else 1
        return result if order == "asc" else -result
    if sort_key == "id":
        return 0
    if left.note_id < right.note_id:
        return -1
    return 1 if left.note_id > right.note_id else 0


def filter_notes(notes, owner=None, tag=None, min_words=None,
                 sort_key="words", order="desc", top=None):
    """Scan active notes with exact predicates and a stable multi-key sort."""
    selected = []
    for note in notes:
        if not note.is_active():
            continue
        if owner is not None and note.owner != owner:
            continue
        if tag is not None and note.tag != tag:
            continue
        if min_words is not None and note.words < min_words:
            continue
        selected.append(note)
    selected.sort(key=cmp_to_key(
        lambda left, right: _compare(left, right, sort_key, order)))
    return selected if top is None else selected[:top]


def owner_leaderboard(notes, top=None):
    """Aggregate per-owner totals and rank by words, notes, then owner."""
    totals = {}
    for note in notes:
        if not note.is_active():
            continue
        row = totals.setdefault(note.owner, {"owner": note.owner,
                                             "notes": 0, "words": 0})
        row["notes"] += 1
        row["words"] += note.words
    rows = list(totals.values())
    rows.sort(key=lambda row: (-row["words"], -row["notes"], row["owner"]))
    return rows if top is None else rows[:top]
