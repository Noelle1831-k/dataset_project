"""State-changing note operations with validation and history recording."""

from history import push_history
from store import MAX_NOTES, MAX_TAGS, find_note, has_tag, make_note


def add_note(state, history, note_id, notebook, score, tag):
    """Register a new active note after duplicate and capacity checks."""
    if find_note(state, note_id) is not None:
        return "DUP_ID"
    if len(state["notes"]) >= MAX_NOTES:
        return "FULL"
    push_history(history, state)
    state["notes"].append(make_note(note_id, notebook, score, tag))
    return None


def archive_note(state, history, note_id):
    """Move one active note into the archived set."""
    note = find_note(state, note_id)
    if note is None:
        return "NO_ID"
    if note["archived"]:
        return "STATE"
    push_history(history, state)
    note["archived"] = True
    return None


def restore_note(state, history, note_id):
    """Return one archived note to the active set."""
    note = find_note(state, note_id)
    if note is None:
        return "NO_ID"
    if not note["archived"]:
        return "STATE"
    push_history(history, state)
    note["archived"] = False
    return None


def add_tag(state, history, note_id, tag):
    """Attach a distinct tag, enforcing the per-note tag limit."""
    note = find_note(state, note_id)
    if note is None:
        return "NO_ID"
    if has_tag(note, tag):
        return "DUP_TAG"
    if len(note["tags"]) >= MAX_TAGS:
        return "TAG_LIMIT"
    push_history(history, state)
    note["tags"].append(tag)
    return None
