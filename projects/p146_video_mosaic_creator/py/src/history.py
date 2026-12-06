"""Undo stack storing inverse-capable snapshots of successful mutations."""

from parser import CommandError
from store import MAX_HISTORY


def can_record(store):
    """Report whether one more action fits in the bounded journal."""
    return len(store.history) < MAX_HISTORY


def record(store, kind, project_id, clip_id, prior):
    """Append an action descriptor and optional prior clip snapshot."""
    entry = {
        "kind": kind,
        "project_id": project_id,
        "clip_id": clip_id,
        "prior": prev_copy(prior),
    }
    store.history.append(entry)


def prev_copy(prior):
    """Copy a clip dictionary so later edits cannot alter history."""
    if prior is None:
        return None
    copied = {}
    for key in prior:
        copied[key] = prior[key]
    return copied


def undo(store):
    """Replay the inverse of the newest action and return its kind."""
    if len(store.history) == 0:
        raise CommandError("UNDO_EMPTY")
    entry = store.history.pop()
    kind = entry["kind"]
    if kind == "CREATE":
        store.projects.pop(entry["project_id"], None)
    elif kind == "ADD":
        store.clips.pop(entry["clip_id"], None)
    else:
        prior = entry["prior"]
        if prior is not None:
            store.clips[entry["clip_id"]] = prev_copy(prior)
    return kind
