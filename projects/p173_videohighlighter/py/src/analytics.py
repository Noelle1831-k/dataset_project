"""Aggregate registry statistics with integer averages, medians and overlaps."""

import query
import store as st


def interval_pairs(clips):
    pairs = 0
    n = len(clips)
    i = 0
    while i < n:
        j = i + 1
        while j < n:
            a = clips[i]
            b = clips[j]
            if a["start"] < b["end"] and b["start"] < a["end"]:
                pairs += 1
            j += 1
        i += 1
    return pairs


def median_score(scores):
    n = len(scores)
    if n == 0:
        return -1
    if n % 2 == 1:
        return scores[n // 2]
    lo = scores[n // 2 - 1]
    hi = scores[n // 2]
    return (lo + hi) // 2


def cmd_stats(store, tokens):
    if len(tokens) != 1:
        return ["ERR ARGS"]
    clips = []
    for cid in query.sorted_ids(store):
        clips.append(st.get_clip(store, cid))
    n = len(clips)
    total = 0
    score_sum = 0
    lo = -1
    hi = -1
    scores = []
    for clip in clips:
        total += clip["end"] - clip["start"]
        score_sum += clip["score"]
        scores.append(clip["score"])
        if lo < 0 or clip["score"] < lo:
            lo = clip["score"]
        if hi < 0 or clip["score"] > hi:
            hi = clip["score"]
    avg = 0
    if n > 0:
        avg = score_sum // n
    scores.sort()
    med = median_score(scores)
    pairs = interval_pairs(clips)
    return ["STATS %d %d %d %d %d %d %d" % (n, total, lo, hi, avg, med, pairs)]
