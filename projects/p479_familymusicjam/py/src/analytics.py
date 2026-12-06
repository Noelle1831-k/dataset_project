"""Integer aggregate statistics for FamilyMusicJam sessions."""

from store import track_score


def lower_median(values):
    if not values:
        return 0
    ordered = sorted(values)
    return ordered[(len(ordered) - 1) // 2]


def compute_stats(rows):
    count = len(rows)
    total_duration = 0
    total_score = 0
    tempo_sum = 0
    muted = 0
    instruments = set()
    durations = []
    min_tempo = -1
    max_tempo = -1
    for tr in rows:
        total_duration += tr["duration"]
        total_score += track_score(tr)
        tempo_sum += tr["tempo"]
        durations.append(tr["duration"])
        instruments.add(tr["instrument"])
        if tr["muted"] == 1:
            muted += 1
        if min_tempo < 0 or tr["tempo"] < min_tempo:
            min_tempo = tr["tempo"]
        if max_tempo < 0 or tr["tempo"] > max_tempo:
            max_tempo = tr["tempo"]
    mean_tempo = 0
    if count > 0:
        mean_tempo = tempo_sum // count
    if min_tempo < 0:
        min_tempo = 0
    if max_tempo < 0:
        max_tempo = 0
    return {
        "count": count,
        "total_duration": total_duration,
        "mean_tempo": mean_tempo,
        "median_duration": lower_median(durations),
        "min_tempo": min_tempo,
        "max_tempo": max_tempo,
        "muted": muted,
        "instruments": len(instruments),
        "total_score": total_score,
    }


def format_stats(stats):
    return (
        "STATS count="
        + str(stats["count"])
        + " total_duration="
        + str(stats["total_duration"])
        + " mean_tempo="
        + str(stats["mean_tempo"])
        + " median_duration="
        + str(stats["median_duration"])
        + " min_tempo="
        + str(stats["min_tempo"])
        + " max_tempo="
        + str(stats["max_tempo"])
        + " muted="
        + str(stats["muted"])
        + " instruments="
        + str(stats["instruments"])
        + " total_score="
        + str(stats["total_score"])
    )


def do_stats(store, tokens):
    if len(tokens) != 1:
        return ["ERR SYNTAX"]
    return [format_stats(compute_stats(store.all()))]
