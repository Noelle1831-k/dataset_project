"""Integer-only aggregate reports for the current drawing."""

from .history import depth


def stats_view(doodle):
    count = len(doodle.strokes)
    total = 0
    inks = []
    for stroke in doodle.strokes:
        total += stroke.ink
        inks.append(stroke.ink)
    inks.sort()
    if count == 0:
        mean = 0
        median = 0
        minimum = 0
        maximum = 0
    else:
        mean = total // count
        median = inks[(count - 1) // 2]
        minimum = inks[0]
        maximum = inks[count - 1]
    line = (f"STATS layers={len(doodle.layers)} strokes={count} ink={total} "
            f"mean={mean} median={median} min={minimum} max={maximum} "
            f"undo={depth(doodle)}")
    return [line]


def histogram_view(doodle, buckets):
    counts = [0] * buckets
    maximum = 0
    for stroke in doodle.strokes:
        if stroke.ink > maximum:
            maximum = stroke.ink
    for stroke in doodle.strokes:
        slot = stroke.ink * buckets // (maximum + 1)
        counts[slot] += 1
    body = " ".join(str(value) for value in counts)
    return [f"HIST {buckets} {body}"]
