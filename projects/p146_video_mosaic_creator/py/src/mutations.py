"""State transitions for projects and clips, with undo recording."""

import history
from parser import CommandError
from store import MAX_CLIPS, MAX_HISTORY, MAX_PROJECTS, new_clip, new_project


def create_project(store, pid, rows, cols):
    """Create an empty rectangular mosaic grid."""
    if store.project(pid) is not None:
        raise CommandError("EXISTS")
    if not store.has_project_capacity():
        raise CommandError("FULL")
    if len(store.history) >= MAX_HISTORY:
        raise CommandError("FULL")
    history.record(store, "CREATE", pid, None, None)
    store.projects[pid] = new_project(pid, rows, cols)
    return "OK CREATE %s %d %d" % (pid, rows, cols)


def add_clip(store, pid, cid, cell, duration_ms, speed_bp):
    """Place a new clip into one free cell."""
    project = store.project(pid)
    if project is None:
        raise CommandError("NOT_FOUND")
    if store.clip(cid) is not None:
        raise CommandError("EXISTS")
    if not store.has_clip_capacity() or len(store.history) >= MAX_HISTORY:
        raise CommandError("FULL")
    if cell >= store.cell_count(project):
        raise CommandError("RANGE")
    if store.cell_owner(pid, cell) is not None:
        raise CommandError("OCCUPIED")
    history.record(store, "ADD", pid, cid, None)
    store.clips[cid] = new_clip(cid, pid, cell, duration_ms, speed_bp)
    return "OK ADD %s %d" % (cid, cell)


def move_clip(store, cid, cell):
    """Relocate a clip while preserving single-cell occupancy."""
    clip = store.clip(cid)
    if clip is None:
        raise CommandError("NOT_FOUND")
    project = store.project(clip["project_id"])
    if cell >= store.cell_count(project):
        raise CommandError("RANGE")
    owner = store.cell_owner(clip["project_id"], cell)
    if owner is not None and owner["id"] != cid:
        raise CommandError("OCCUPIED")
    if len(store.history) >= MAX_HISTORY:
        raise CommandError("FULL")
    history.record(store, "MOVE", clip["project_id"], cid, dict(clip))
    clip["cell"] = cell
    return "OK MOVE %s %d" % (cid, cell)


def update_clip(store, cid, duration_ms, speed_bp):
    """Update duration and speed, recording the prior clip snapshot."""
    clip = store.clip(cid)
    if clip is None:
        raise CommandError("NOT_FOUND")
    if len(store.history) >= MAX_HISTORY:
        raise CommandError("FULL")
    history.record(store, "UPDATE", clip["project_id"], cid, dict(clip))
    clip["duration_ms"] = duration_ms
    clip["speed_bp"] = speed_bp
    return "OK UPDATE %s %d %d" % (cid, duration_ms, speed_bp)


def remove_clip(store, cid):
    """Delete a clip after saving its complete prior state."""
    clip = store.clip(cid)
    if clip is None:
        raise CommandError("NOT_FOUND")
    if len(store.history) >= MAX_HISTORY:
        raise CommandError("FULL")
    history.record(store, "REMOVE", clip["project_id"], cid, dict(clip))
    del store.clips[cid]
    return "OK REMOVE %s" % cid
