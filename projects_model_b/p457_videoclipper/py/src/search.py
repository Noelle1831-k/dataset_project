"""Predicate filtering, range scans, and stable multi-key ordering."""


def sort_value(clip, sort_key):
    if sort_key == "len":
        return clip.length_ms
    if sort_key == "start":
        return clip.start_ms
    if sort_key == "end":
        return clip.end_ms
    if sort_key == "priority":
        return clip.priority
    if sort_key == "score":
        return clip.score_bp
    return clip.ident


def order_clips(clips, sort_key, descending):
    """Sort by the requested key while preserving id-ascending ties."""
    ordered = sorted(clips, key=lambda clip: clip.ident)
    ordered.sort(key=lambda clip: sort_value(clip, sort_key),
                 reverse=descending)
    return ordered


def select_clips(registry, source, min_len, max_len, sort_key, order, limit):
    """Return (total_matches, displayed_rows) for a filter request."""
    matches = []
    for clip in registry.all_clips():
        if source != "*" and clip.source != source:
            continue
        if clip.length_ms < min_len or clip.length_ms > max_len:
            continue
        matches.append(clip)
    ordered = order_clips(matches, sort_key, order == "desc")
    return len(ordered), ordered[:limit]
