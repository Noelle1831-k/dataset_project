"""Bounded snapshot history and inverse state replay."""

MAX_HISTORY = 32


def clone_state(state):
    """Copy all note fields so a later mutation cannot alter the snapshot."""
    notes = []
    for note in state["notes"]:
        notes.append(
            {
                "id": note["id"],
                "notebook": note["notebook"],
                "score": note["score"],
                "tags": list(note["tags"]),
                "archived": note["archived"],
            }
        )
    return {"notes": notes}


def push_history(history, state):
    """Record the current state, dropping the oldest snapshot when full."""
    if len(history) >= MAX_HISTORY:
        history.pop(0)
    history.append(clone_state(state))


def undo_last(history, state):
    """Restore the newest snapshot, if any, and consume it."""
    if not history:
        return "EMPTY_HISTORY"
    snapshot = history.pop()
    state["notes"] = snapshot["notes"]
    return None
