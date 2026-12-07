"""Deterministic multi-key ordering with ascending id tie-break."""


def key_value(frame, sortkey):
    if sortkey == "x":
        return frame.x
    if sortkey == "y":
        return frame.y
    if sortkey == "area":
        return frame.area()
    if sortkey == "border":
        return frame.border
    return frame.id


def compare(a, b, sortkey):
    ka = key_value(a, sortkey)
    kb = key_value(b, sortkey)
    if ka < kb:
        return -1
    if ka > kb:
        return 1
    if a.id < b.id:
        return -1
    if a.id > b.id:
        return 1
    return 0


def sort_frames(frames, sortkey):
    """Stable insertion sort keeps parity identical across all four ports."""
    out = list(frames)
    i = 1
    while i < len(out):
        cur = out[i]
        j = i - 1
        while j >= 0:
            if compare(out[j], cur, sortkey) <= 0:
                break
            out[j + 1] = out[j]
            j -= 1
        out[j + 1] = cur
        i += 1
    return out


def top_k(frames, sortkey, k):
    ordered = sort_frames(frames, sortkey)
    if k >= len(ordered):
        return ordered
    if k <= 0:
        return []
    return ordered[:k]


def rank_position(frames, fid, sortkey):
    """1-based position of fid in the sorted order, or 0 when absent."""
    ordered = sort_frames(frames, sortkey)
    pos = 0
    for frame in ordered:
        pos += 1
        if frame.id == fid:
            return pos
    return 0


def descending(frames, sortkey):
    ordered = sort_frames(frames, sortkey)
    out = []
    i = len(ordered) - 1
    while i >= 0:
        out.append(ordered[i])
        i -= 1
    return out
