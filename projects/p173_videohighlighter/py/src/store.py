"""Clip registry, reel configuration and snapshot helpers."""

CAPACITY = 200
DEFAULT_TARGET_MS = 60000
DEFAULT_MAX_CLIPS = 10
DEFAULT_MIN_SCORE = 0


def new_store():
    return {
        "clips": {},
        "target_ms": DEFAULT_TARGET_MS,
        "max_clips": DEFAULT_MAX_CLIPS,
        "min_score": DEFAULT_MIN_SCORE,
    }


def clip_count(store):
    return len(store["clips"])


def has_clip(store, cid):
    return cid in store["clips"]


def get_clip(store, cid):
    return store["clips"].get(cid)


def put_clip(store, clip):
    store["clips"][clip["id"]] = clip


def drop_clip(store, cid):
    if cid in store["clips"]:
        del store["clips"][cid]
        return True
    return False


def clip_ids(store):
    return list(store["clips"].keys())


def set_config(store, target_ms, max_clips, min_score):
    store["target_ms"] = target_ms
    store["max_clips"] = max_clips
    store["min_score"] = min_score


def snapshot(store):
    copy = {}
    for cid, clip in store["clips"].items():
        copy[cid] = dict(clip)
    return (copy, store["target_ms"], store["max_clips"], store["min_score"])


def restore(store, snap):
    clips, target_ms, max_clips, min_score = snap
    fresh = {}
    for cid, clip in clips.items():
        fresh[cid] = dict(clip)
    store["clips"] = fresh
    store["target_ms"] = target_ms
    store["max_clips"] = max_clips
    store["min_score"] = min_score
