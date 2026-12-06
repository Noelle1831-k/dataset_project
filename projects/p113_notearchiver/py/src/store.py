"""Core note container and lookup helpers."""

MAX_NOTES = 512
MAX_TAGS = 4


def new_state():
    """Create an empty engine state."""
    return {"notes": []}


def find_note(state, note_id):
    """Return the note object with the requested id, or None."""
    for note in state["notes"]:
        if note["id"] == note_id:
            return note
    return None


def has_tag(note, tag):
    """Check whether a note already carries a tag."""
    for existing in note["tags"]:
        if existing == tag:
            return True
    return False


def make_note(note_id, notebook, score, tag):
    """Build a fresh active note with one tag."""
    return {
        "id": note_id,
        "notebook": notebook,
        "score": score,
        "tags": [tag],
        "archived": False,
    }


def notes_in_notebook(state, notebook):
    """Yield every note belonging to a notebook."""
    for note in state["notes"]:
        if note["notebook"] == notebook:
            yield note
