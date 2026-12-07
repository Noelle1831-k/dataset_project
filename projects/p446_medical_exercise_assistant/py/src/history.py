"""Snapshot stack supporting deterministic multi-command rollback."""

MAX_HISTORY = 256


def clone_exercises(store):
    """Copy exercise records deeply enough for an independent snapshot."""
    return {key: dict(value) for key, value in store.exercises.items()}


def clone_prescriptions(store):
    """Copy every nested prescription dictionary."""
    copied = {}
    for patient, bucket in store.prescriptions.items():
        copied[patient] = {key: dict(value) for key, value in bucket.items()}
    return copied


def capture(store, action):
    """Push the state preceding one successful mutation."""
    if len(store.history) >= MAX_HISTORY:
        store.history.pop(0)
    store.history.append({
        "action": action,
        "exercises": clone_exercises(store),
        "prescriptions": clone_prescriptions(store),
    })


def undo(store):
    """Restore the newest snapshot; return its forwarding action name."""
    if len(store.history) == 0:
        return None
    frame = store.history.pop()
    store.exercises = frame["exercises"]
    store.prescriptions = frame["prescriptions"]
    return frame["action"]
