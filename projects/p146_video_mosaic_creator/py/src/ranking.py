"""Deterministic playback ranking with integer duration arithmetic."""

from parser import CommandError


def effective_ms(clip):
    """Ceiling effective milliseconds for a basis-point speed."""
    numerator = clip["duration_ms"] * 10000
    return (numerator + clip["speed_bp"] - 1) // clip["speed_bp"]


def comes_before(left, right):
    """Longer playback first, then cell and id as stable tie-breakers."""
    left_eff = effective_ms(left)
    right_eff = effective_ms(right)
    if left_eff != right_eff:
        return left_eff > right_eff
    if left["cell"] != right["cell"]:
        return left["cell"] < right["cell"]
    return left["id"] < right["id"]


def insertion_order(clips):
    """Sort a copy with explicit stable insertion sort."""
    ordered = []
    for clip in clips:
        ordered.append(clip)
    index = 1
    while index < len(ordered):
        current = ordered[index]
        cursor = index - 1
        while cursor >= 0 and comes_before(current, ordered[cursor]):
            ordered[cursor + 1] = ordered[cursor]
            cursor -= 1
        ordered[cursor + 1] = current
        index += 1
    return ordered


def rank_report(store, pid, limit):
    """Render the top-k ranking, clipping the limit to available clips."""
    project = store.project(pid)
    if project is None:
        raise CommandError("NOT_FOUND")
    ordered = insertion_order(store.project_clips(pid))
    count = min(limit, len(ordered))
    lines = ["RANK %s %d" % (pid, count)]
    for offset in range(count):
        clip = ordered[offset]
        lines.append(
            "%d %s %d %d"
            % (offset + 1, clip["id"], effective_ms(clip), clip["cell"])
        )
    lines.append("END %d" % count)
    return "\n".join(lines)
