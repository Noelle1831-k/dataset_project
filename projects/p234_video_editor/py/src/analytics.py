"""Aggregate statistics and export cost reports."""

from query import collect_range, filtered_clips
from ranking import best_clip


def duration_median(store):
    if not store.clips:
        return 0
    values = sorted(clip.duration for clip in store.clips)
    size = len(values)
    middle = size // 2
    if size % 2 == 1:
        return values[middle]
    return (values[middle - 1] + values[middle]) // 2


def render_stats(store):
    count = store.count()
    total = sum(clip.duration for clip in store.clips)
    average = 0 if count == 0 else total // count
    median = duration_median(store)
    overlays = sum(clip.overlays for clip in store.clips)
    audio_sum = sum(clip.gain for clip in store.clips)
    filtered = len(filtered_clips(store))
    best = best_clip(store)
    best_id = "-" if best is None else best.cid
    print(f"STATS {count} {total} {average} {median} {overlays} "
          f"{audio_sum} {filtered} {best_id}")


def render_export(store, low, high):
    selected = collect_range(store, low, high)
    source_duration = 0
    cost = 0
    for clip in selected:
        source_duration += clip.duration
        cost += clip.duration
        cost += (clip.duration * clip.intensity) // 20000
        cost += clip.overlays * 500
        if clip.gain >= 0:
            cost += clip.gain * 2
        else:
            cost += (-clip.gain) * 2
    print(f"EXPORT {len(selected)} {source_duration} {cost}")
    return cost
