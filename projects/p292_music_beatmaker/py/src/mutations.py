from history import push_undo
from store import MAX_HITS, drop_hit, find_hit, put_hit


def add_hit(state, hit_id, sound, step, velocity):
    if find_hit(state, hit_id) is not None:
        return "DUP"
    if len(state.hits) >= MAX_HITS:
        return "CAP"
    hit = {"id": hit_id, "sound": sound, "step": step, "vel": velocity}
    if not put_hit(state, hit):
        return "CAP"
    push_undo(state, "ADD", hit_id, None)
    return None


def set_hit(state, hit_id, field, value):
    old = find_hit(state, hit_id)
    if old is None:
        return "NOTFOUND"
    updated = dict(old)
    updated[field] = value
    state.hits[hit_id] = updated
    push_undo(state, "SET", hit_id, dict(old))
    return None


def delete_hit(state, hit_id):
    old = find_hit(state, hit_id)
    if old is None:
        return "NOTFOUND"
    drop_hit(state, hit_id)
    push_undo(state, "DEL", hit_id, dict(old))
    return None


def change_config(state, bpm, swing, grid):
    state.bpm = bpm
    state.swing = swing
    state.grid = grid
    return "OK"
