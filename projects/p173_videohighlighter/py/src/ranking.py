"""Deterministic priority ordering and greedy reel packing."""

import query
import store as st


def duration(clip):
    return clip["end"] - clip["start"]


def rank_key(clip):
    return (-clip["score"], duration(clip), clip["start"], clip["id"])


def overlaps(a, b):
    if a["start"] >= b["end"]:
        return False
    if b["start"] >= a["end"]:
        return False
    return True


def eligible(store):
    pool = []
    for cid in query.sorted_ids(store):
        clip = st.get_clip(store, cid)
        if clip["score"] >= store["min_score"]:
            pool.append(clip)
    pool.sort(key=rank_key)
    return pool


def select_reel(store):
    pool = eligible(store)
    chosen = []
    total = 0
    for clip in pool:
        if len(chosen) >= store["max_clips"]:
            break
        if total >= store["target_ms"]:
            break
        span = duration(clip)
        if total + span > store["target_ms"]:
            continue
        clash = False
        for picked in chosen:
            if overlaps(clip, picked):
                clash = True
                break
        if clash:
            continue
        chosen.append(clip)
        total += span
    return chosen, total


def cmd_build(store, tokens):
    if len(tokens) != 1:
        return ["ERR ARGS"]
    chosen, total = select_reel(store)
    score_sum = 0
    for clip in chosen:
        score_sum += clip["score"]
    count = len(chosen)
    avg = 0
    if count > 0:
        avg = score_sum // count
    skipped = st.clip_count(store) - count
    lines = ["REEL %d %d %d %d %d" % (count, total, score_sum, avg, skipped)]
    for clip in chosen:
        lines.append("H %s %d %d %d" % (clip["id"], clip["start"], clip["end"], clip["score"]))
    return lines
