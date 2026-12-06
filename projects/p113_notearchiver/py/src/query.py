"""Filtering predicates for archived note retrieval."""


def note_matches(note, tag, min_score):
    """Return true only for archived notes meeting both search criteria."""
    if not note["archived"]:
        return False
    if note["score"] < min_score:
        return False
    return tag in note["tags"]


def search_archived(state, tag, min_score):
    """Collect archived notes carrying a tag and meeting a score floor."""
    matches = []
    for note in state["notes"]:
        if note_matches(note, tag, min_score):
            matches.append(note)
    return matches


def count_archived(state, notebook):
    """Count archived notes belonging to a notebook."""
    total = 0
    for note in state["notes"]:
        if note["notebook"] != notebook:
            continue
        if note["archived"]:
            total += 1
    return total


def count_active(state, notebook):
    """Count active notes belonging to a notebook."""
    total = 0
    for note in state["notes"]:
        if note["notebook"] != notebook:
            continue
        if not note["archived"]:
            total += 1
    return total
