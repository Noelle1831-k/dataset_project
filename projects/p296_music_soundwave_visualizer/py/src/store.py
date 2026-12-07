"""Core track containers, capacity limits and id-based lookup."""
from parser import AMP_MAX, AMP_MIN

MAX_TRACKS = 64
MAX_SAMPLES = 512
MAX_HISTORY = 256
MAX_PUSH = 32


def init_store():
    """A store keeps tracks by id plus an insertion order list."""
    return {"tracks": {}, "order": []}


def make_track(tid, title, rate, style):
    """Build a fresh track with a neutral 1x view and no samples."""
    return {
        "id": tid,
        "title": title,
        "rate": rate,
        "style": style,
        "zoom": 100,
        "pan": 0,
        "rot": 0,
        "samples": [],
    }


def clone_track(track):
    """Deep copy a track so undo snapshots never alias live samples."""
    copy = dict(track)
    copy["samples"] = list(track["samples"])
    return copy


def get_track(store, tid):
    return store["tracks"].get(tid)


def has_track(store, tid):
    return tid in store["tracks"]


def add_track(store, track):
    if len(store["tracks"]) >= MAX_TRACKS or track["id"] in store["tracks"]:
        return False
    store["tracks"][track["id"]] = track
    store["order"].append(track["id"])
    return True


def drop_track(store, tid):
    track = store["tracks"].pop(tid, None)
    if track is None:
        return None
    store["order"] = [x for x in store["order"] if x != tid]
    return track


def amplitude_ok(value):
    return value is not None and AMP_MIN <= value <= AMP_MAX
