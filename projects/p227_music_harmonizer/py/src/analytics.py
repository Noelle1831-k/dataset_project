def mean(values):
    if not values:
        return 0
    total = 0
    for value in values:
        total += value
    return total // len(values)


def median(values):
    if not values:
        return 0
    ordered = sorted(values)
    middle = len(ordered) // 2
    if len(ordered) % 2 == 1:
        return ordered[middle]
    return (ordered[middle - 1] + ordered[middle]) // 2


def aggregate(store):
    tempos = []
    scores = []
    levels = []
    note_total = 0
    harmony_total = 0
    for track in store.tracks:
        tempos.append(track.tempo)
        scores.append(track.score)
        levels.append(track.level)
        note_total += track.note_count()
        harmony_total += track.harmony_count()
    result = {
        "tracks": len(store.tracks),
        "notes": note_total,
        "harmony": harmony_total,
        "avg_tempo": mean(tempos),
        "median_tempo": median(tempos),
        "avg_level": mean(levels),
        "max_score": max(scores) if scores else 0,
        "min_score": min(scores) if scores else 0,
    }
    return result


def stats_line(store):
    data = aggregate(store)
    return (
        "STATS tracks={} notes={} harmony={} avg_tempo={} median_tempo={} "
        "avg_level={} max_score={} min_score={}"
    ).format(
        data["tracks"],
        data["notes"],
        data["harmony"],
        data["avg_tempo"],
        data["median_tempo"],
        data["avg_level"],
        data["max_score"],
        data["min_score"],
    )
