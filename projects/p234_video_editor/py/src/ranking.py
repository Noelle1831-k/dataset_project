"""Deterministic quality scoring and top-K ordering."""

from parser import FILTER_WEIGHTS, trunc_div


def score_clip(clip):
    duration_part = clip.duration // 10
    filter_part = (clip.intensity * FILTER_WEIGHTS[clip.filter]) // 10000
    overlay_part = clip.overlays * 120
    audio_part = trunc_div(clip.gain, 10)
    return duration_part + filter_part + overlay_part + audio_part


def rank_items(store, limit):
    ranked = [(score_clip(clip), clip) for clip in store.clips]
    ranked.sort(key=lambda item: (-item[0], item[1].start, item[1].cid))
    if limit > len(ranked):
        limit = len(ranked)
    return ranked[:limit]


def best_clip(store):
    ranked = rank_items(store, 1)
    return None if not ranked else ranked[0][1]


def render_rank(store, limit):
    ranked = rank_items(store, limit)
    print(f"RANK {len(ranked)}")
    for score, clip in ranked:
        print(f"R {clip.cid} {score}")
    return len(ranked)
