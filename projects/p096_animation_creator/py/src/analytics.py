"""Per-track motion metrics and whole-session aggregate statistics."""


def track_motion(track):
    total = 0
    i = 0
    while i + 1 < len(track.frames):
        first = track.frames[i]
        second = track.frames[i + 1]
        dx = second[1] - first[1]
        dy = second[2] - first[2]
        if dx < 0:
            dx = -dx
        if dy < 0:
            dy = -dy
        total += dx + dy
        i += 1
    return total


def median_value(values):
    count = len(values)
    if count == 0:
        return 0
    if count % 2 == 1:
        return values[count // 2]
    return (values[count // 2 - 1] + values[count // 2]) // 2


def cmd_stats(store, args):
    if len(args) != 0:
        return "ERR ARG"
    tracks = store.tracks
    count = len(tracks)
    keys = 0
    motion = 0
    low_frame = -1
    high_frame = -1
    motions = []
    for track in tracks:
        keys += track.key_count()
        value = track_motion(track)
        motion += value
        motions.append(value)
        if track.key_count() > 0:
            first_frame = track.frames[0][0]
            last_frame = track.frames[len(track.frames) - 1][0]
            if low_frame < 0 or first_frame < low_frame:
                low_frame = first_frame
            if high_frame < 0 or last_frame > high_frame:
                high_frame = last_frame
    mean = 0
    if count > 0:
        mean = keys // count
    span = 0
    if low_frame >= 0:
        span = high_frame - low_frame
    motions.sort()
    return "STATS tracks=%d keys=%d motion=%d mean=%d median=%d span=%d" % (
        count,
        keys,
        motion,
        mean,
        median_value(motions),
        span,
    )
