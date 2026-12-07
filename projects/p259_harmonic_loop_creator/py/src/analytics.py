"""Aggregate statistics and report formatting over the progression."""

import parser


def median_beats(store):
    if store.count() == 0:
        return 0
    values = sorted(step["beats"] for step in store.steps)
    middle = len(values) // 2
    if len(values) % 2 == 1:
        return values[middle]
    return (values[middle - 1] + values[middle]) // 2


def dominant_quality(store):
    counts = {}
    for step in store.steps:
        counts[step["quality"]] = counts.get(step["quality"], 0) + 1
    best_name = "none"
    best_count = 0
    for name in sorted(counts):
        if counts[name] > best_count:
            best_name = name
            best_count = counts[name]
    return best_name


def distinct_roots(store):
    seen = set()
    for step in store.steps:
        seen.add(step["root"])
    return len(seen)


def stats(store, args):
    if len(args) != 0:
        return ["ERR ARGS"]
    count = store.count()
    beats = store.beats_total()
    velocity = 0
    for step in store.steps:
        velocity += step["velocity"]
    millis = beats * 60000 // store.bpm
    mean_beats = beats // count if count > 0 else 0
    mean_velocity = velocity // count if count > 0 else 0
    line = "STATS count=%d beats=%d ms=%d mean_beats=%d median_beats=%d mean_vel=%d roots=%d top_quality=%s shift=%d" % (
        count, beats, millis, mean_beats, median_beats(store), mean_velocity,
        distinct_roots(store), dominant_quality(store), store.shift)
    return [line]

