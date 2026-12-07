"""Deterministic top-K ranking with stable tie-breaking."""


def compare(a, b):
    """Ordering: higher rating first, then lexicographically smaller id."""
    if a.rating > b.rating:
        return -1
    if a.rating < b.rating:
        return 1
    if a.fid < b.fid:
        return -1
    if a.fid > b.fid:
        return 1
    return 0


def seed_list(frames):
    """Insertion sort shim used for small candidate windows."""
    result = []
    for frame in frames:
        pos = len(result)
        for i in range(len(result)):
            if compare(frame, result[i]) < 0:
                pos = i
                break
        result.insert(pos, frame)
    return result


def select_top(frames, k):
    """Partial selection: repeatedly pull the best remaining candidate."""
    pool = list(frames)
    chosen = []
    while len(chosen) < k and len(pool) > 0:
        best = 0
        for i in range(1, len(pool)):
            if compare(pool[i], pool[best]) < 0:
                best = i
        chosen.append(pool.pop(best))
    return chosen


def rank(store, k):
    if k <= 0 or k > 100:
        return "ERR RANGE", []
    pool = store.all_frames()
    if len(pool) > 64:
        pool = seed_list(pool)
        candidates = pool[:min(len(pool), k + 8)]
    else:
        candidates = seed_list(pool)
    chosen = select_top(candidates, k)
    lines = []
    pos = 1
    for frame in chosen:
        lines.append("#" + str(pos) + " " + frame.fid + " " + str(frame.rating))
        pos += 1
    return "RANK " + str(len(chosen)), lines
