"""Deterministic multi-key ordering for notes."""


def note_key(note):
    """Higher scores first, then higher degree, then smaller stable id."""
    return (-note.score, -len(note.nbrs), note.id)


def compare_notes(left, right):
    """Compare two notes by the canonical key."""
    left_key = note_key(left)
    right_key = note_key(right)
    if left_key < right_key:
        return -1
    if left_key > right_key:
        return 1
    return 0


def sort_notes(notes):
    """Stable insertion ordering keeps tie-breaking explicit and inspectable."""
    ordered = list(notes)
    for index in range(1, len(ordered)):
        current = ordered[index]
        cursor = index
        while cursor > 0 and compare_notes(current, ordered[cursor - 1]) < 0:
            ordered[cursor] = ordered[cursor - 1]
            cursor -= 1
        ordered[cursor] = current
    return ordered


def top_k(notes, limit):
    """Select at most limit notes using the same canonical ordering."""
    ordered = sort_notes(notes)
    if limit <= 0 or not ordered:
        return []
    return ordered[:limit]
