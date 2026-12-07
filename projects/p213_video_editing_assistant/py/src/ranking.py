"""Integer quality scoring and deterministic ranking."""

from store import clamp


def score_of(item):
    base = item["quality"] * 100
    flow_distance = abs(item["transition_ms"] - 500)
    flow = 1000 - min(1000, flow_distance)
    target_cuts = item["duration_ms"] // 1000
    rhythm_distance = abs(item["cuts"] - target_cuts) * 20
    rhythm = 1000 - min(1000, rhythm_distance)
    boost = item["boost"] * 10
    total = base + flow + rhythm + boost
    return clamp(total, 0, 10000)


def rank_key(item):
    return (-score_of(item), item["id"])


def ranked_clips(store, wanted):
    clips = list(store.items.values())
    if wanted < 1 or len(clips) == 0:
        return []
    clips.sort(key=rank_key)
    limit = min(wanted, len(clips))
    return clips[:limit]
