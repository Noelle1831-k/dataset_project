"""Range predicates, canonical pitch rendering and deterministic top-K ranking."""
from domain import scale_span


def filter_pitches(scale, low, high):
    """Select pitches in an inclusive MIDI range, already sorted."""
    return [pitch for pitch in sorted(scale.pitches) if low <= pitch <= high]


def format_pitches(pitches):
    """Render a comma-separated pitch list, including the empty case."""
    return ",".join(str(pitch) for pitch in pitches)


def rank_scales(scales, limit):
    """Sort by count desc, span desc, root asc, identifier asc."""
    ordered = sorted(
        scales,
        key=lambda scale: (-len(scale.pitches), -scale_span(scale), scale.root, scale.sid),
    )
    return ordered[:limit]


def leaderboard_lines(scales, limit):
    """Build the multi-line leaderboard response."""
    total = len(scales)
    shown = min(limit, total)
    lines = ["LEADERBOARD total=" + str(total) + " shown=" + str(shown)]
    ranked = rank_scales(scales, limit)
    for index, scale in enumerate(ranked):
        lines.append(
            "RANK " + str(index + 1) + " id=" + scale.sid
            + " count=" + str(len(scale.pitches))
            + " span=" + str(scale_span(scale))
            + " root=" + str(scale.root)
        )
    return lines
