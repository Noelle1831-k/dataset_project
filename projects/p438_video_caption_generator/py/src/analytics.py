"""Aggregate report metrics: totals, floored means, integer medians."""

import ranking


def summarise(store):
    """Collect registry-wide counters without any floating point math."""
    videos = store.all_videos()
    lengths = []
    words = 0
    over_budget = 0
    total_dur = 0
    for video in videos:
        total_dur += video.dur
        for seg in video.segs:
            span = seg["end"] - seg["start"]
            lengths.append(span)
            text = seg["text"]
            words += len(text.split())
            if len(text) > ranking.char_budget(span):
                over_budget += 1
    generated = 0
    score_sum = 0
    for video in videos:
        if video.generated:
            generated += 1
            score_sum += video.score
    mean_score = 0
    if generated > 0:
        mean_score = score_sum // generated
    median_seg = 0
    if lengths:
        lengths.sort()
        n = len(lengths)
        mid = n // 2
        if n % 2 == 1:
            median_seg = lengths[mid]
        else:
            median_seg = (lengths[mid - 1] + lengths[mid]) // 2
    return {
        "videos": len(videos),
        "generated": generated,
        "segs": len(lengths),
        "dur": total_dur,
        "mean": mean_score,
        "median": median_seg,
        "over": over_budget,
        "words": words,
    }


def format_stats(metrics):
    return (
        f"OK STATS {metrics['videos']} {metrics['generated']} {metrics['segs']} "
        f"{metrics['dur']} {metrics['mean']} {metrics['median']} "
        f"{metrics['over']} {metrics['words']}"
    )


def handle_stats(store, args):
    if args:
        return ["ERR ARG"]
    return [format_stats(summarise(store))]
