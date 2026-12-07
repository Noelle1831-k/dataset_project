"""State transitions for ADD / SET / DEL with invariant checks."""

from store import Track


def add_track(store, history, track_id, features):
    """Create a new track. Returns (ok, payload) where payload is a message."""
    if store.has(track_id):
        return False, "DUP_ID"
    track = Track(track_id, features[0], features[1], features[2], features[3])
    history.record_add(track_id, store.get(track_id))
    store.put(track)
    return True, track


def set_track(store, history, track_id, features):
    """Replace features of an existing track, snapshotting the pre-image."""
    existing = store.get(track_id)
    if existing is None:
        return False, "NO_ID"
    history.record_set(track_id, existing)
    replacement = Track(track_id, features[0], features[1], features[2], features[3])
    store.put(replacement)
    return True, replacement


def delete_track(store, history, track_id):
    """Delete a track, snapshotting it so UNDO can resurrect it."""
    existing = store.get(track_id)
    if existing is None:
        return False, "NO_ID"
    history.record_del(track_id, existing)
    store.remove(track_id)
    return True, track_id


def apply_snapshot(store, track_id, snapshot):
    """Undo primitive: restore either a track object or absence (None)."""
    if snapshot is None:
        if store.has(track_id):
            store.remove(track_id)
        return "del"
    store.put(snapshot.copy())
    return "put"


def invariant_ok(track):
    """Sanity guard used by mutations before committing a track."""
    if track is None:
        return False
    if len(track.track_id) == 0:
        return False
    if track.tempo < 30 or track.tempo > 300:
        return False
    for value in track.features()[1:]:
        if value < 0 or value > 100:
            return False
    return track.score >= 0
