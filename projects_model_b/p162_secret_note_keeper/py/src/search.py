"""Predicate filtering and deterministic multi-key note ordering."""


def filter_notes(notes, notebook, min_priority):
    """Keep notes matching an exact notebook (or '*') and priority floor."""
    result = []
    for note in notes:
        if notebook != "*" and note.notebook != notebook:
            continue
        if note.priority < min_priority:
            continue
        result.append(note)
    return result


def sort_notes(notes, order):
    """Return a sorted copy using stable, fully specified tie-breakers."""
    if order == "id":
        return sorted(notes, key=lambda note: note.id)
    if order == "priority":
        return sorted(notes, key=lambda note: (-note.priority, note.id))
    return sorted(notes, key=lambda note: (note.title, note.id))


def rank_notes(notes, limit):
    """Leaderboard order: priority descending, then title, then id."""
    ranked = sorted(notes, key=lambda note: (-note.priority, note.title, note.id))
    return ranked[:limit]


def best_by_notebook(notes, notebook):
    """Return the highest-priority note for one notebook, if any."""
    candidates = filter_notes(notes, notebook, 0)
    if not candidates:
        return None
    return sort_notes(candidates, "priority")[0]


def range_scan(notes, low_priority, high_priority):
    """Inclusive priority window; useful for threshold investigations."""
    if low_priority > high_priority:
        return []
    return [note for note in notes
            if low_priority <= note.priority <= high_priority]
