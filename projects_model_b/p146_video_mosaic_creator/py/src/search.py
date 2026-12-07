"""Predicate filtering, multi-key ordering and top-K selection."""

import domain


def matches(clip, min_motion, tag):
    """Conjunction of the motion floor and the optional tag filter."""
    if clip.motion < min_motion:
        return False
    if tag != domain.TAG_ANY and clip.tag != tag:
        return False
    return True


def filter_clips(clips, min_motion, tag):
    """Filter then order by motion desc, duration desc, clip id asc."""
    found = [clip for clip in clips.values() if matches(clip, min_motion, tag)]
    found.sort(key=lambda clip: (-clip.motion, -clip.duration_ms, clip.clip_id))
    return found


def cell_effects(registry, speed_bp):
    """Build one row per filled cell, ordered by ascending cell index."""
    effects = []
    for index in sorted(registry.cells):
        clip = registry.get_clip(registry.cells[index])
        if clip is None:
            continue
        effects.append(
            {
                "cell": index,
                "clip": clip,
                "eff": domain.effective_ms(clip.duration_ms, speed_bp),
            }
        )
    return effects


def top_rows(effects, limit):
    """Rank filled cells by motion desc, effective duration desc, id asc."""
    ordered = sorted(effects, key=lambda row: (-row["clip"].motion, -row["eff"], row["clip"].clip_id))
    if limit > len(ordered):
        limit = len(ordered)
    return ordered[:limit]
