"""Timeline interval scans and clip listing."""

def clip_intersects(clip, low, high):
    return clip.start <= high and clip.end() >= low


def collect_range(store, low, high):
    selected = [clip for clip in store.clips if clip_intersects(clip, low, high)]
    selected.sort(key=lambda clip: (clip.start, clip.cid))
    return selected


def render_query(store, low, high):
    selected = collect_range(store, low, high)
    total = sum(clip.duration for clip in selected)
    print(f"QUERY {len(selected)} {total}")
    for clip in selected:
        print(f"C {clip.cid} {clip.start} {clip.duration} {clip.kind} "
              f"{clip.gain} {clip.filter} {clip.intensity} {clip.overlays}")
    return len(selected), total


def filtered_clips(store):
    return [clip for clip in store.clips if clip.filter != "none"]


def kind_count(store, kind):
    count = 0
    for clip in store.clips:
        if clip.kind == kind:
            count += 1
    return count
