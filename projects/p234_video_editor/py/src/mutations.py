"""State transitions for clip creation and editing."""

from parser import MAX_OVERLAYS, trunc_div
from store import Clip


def add_clip(store, cid, start, duration, kind, gain):
    if store.find(cid) is not None:
        return "DUP"
    clip = Clip(cid, start, duration, kind, gain)
    if not store.insert(clip):
        return "LIMIT"
    return None


def trim_clip(store, cid, duration):
    clip = store.find(cid)
    if clip is None:
        return "ID"
    if duration < 1 or duration > 1000000:
        return "ARG"
    clip.duration = duration
    return None


def merge_clips(store, first_id, second_id, new_id):
    first = store.find(first_id)
    second = store.find(second_id)
    if first is None or second is None:
        return "ID"
    if store.find(new_id) is not None:
        return "DUP"
    if first.cid == second.cid or first.kind != second.kind:
        return "MERGE"
    if second.start != first.start + first.duration:
        return "MERGE"
    total = first.duration + second.duration
    if total > 1000000:
        return "ARG"
    merged = Clip(new_id, first.start, total, first.kind,
                  trunc_div(first.gain * first.duration + second.gain * second.duration, total))
    merged.filter = first.filter
    merged.intensity = trunc_div(
        first.intensity * first.duration + second.intensity * second.duration, total)
    merged.overlays = min(MAX_OVERLAYS, first.overlays + second.overlays)
    keep = [clip for clip in store.clips if clip.cid not in (first_id, second_id)]
    store.clips = keep
    store.clips.append(merged)
    return None


def effect_clip(store, cid, filter_name, intensity):
    clip = store.find(cid)
    if clip is None:
        return "ID"
    clip.filter = filter_name
    clip.intensity = intensity
    return None


def audio_clip(store, cid, gain):
    clip = store.find(cid)
    if clip is None:
        return "ID"
    clip.gain = gain
    return None


def overlay_clip(store, cid, count):
    clip = store.find(cid)
    if clip is None:
        return "ID"
    if count < 0 or count > MAX_OVERLAYS:
        return "ARG"
    clip.overlays = count
    return None
