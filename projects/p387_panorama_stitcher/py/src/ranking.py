"""Deterministic multi-key ordering for alignment and area ranking."""


def area_of(frame):
    return frame.w * frame.h


def compare_key(frame):
    return (-area_of(frame), -frame.lum, frame.fid)


def order_for_align(store):
    frames = list(store.frames)
    frames.sort(key=lambda frame: (frame.x, frame.y, frame.fid))
    return frames


def rank_frames(store, limit):
    frames = list(store.frames)
    frames.sort(key=compare_key)
    if limit < len(frames):
        del frames[limit:]
    return frames


def rank_ids(store, limit):
    chosen = rank_frames(store, limit)
    labels = []
    for frame in chosen:
        labels.append(frame.fid)
    return labels
