"""Harmonic entities, chord vocabulary, and integer scoring rules."""

QUALITIES = ("maj", "min", "dim", "aug", "sus")
QUALITY_BONUS = {"maj": 8, "min": 6, "dim": 3, "aug": 4, "sus": 5}
STABLE = "stable"
DENSE = "dense"


def make_loop(loop_id, tempo, key):
    """Build an empty progression with immutable tonal metadata."""
    return {"id": loop_id, "tempo": tempo, "key": key, "chords": {}}


def make_chord(degree, quality, beats):
    """Build one normalized chord event."""
    return {"degree": degree, "quality": quality, "beats": beats}


def chord_points(chord):
    """Return the exact integer contribution of one event."""
    return chord["beats"] * 10 + QUALITY_BONUS[chord["quality"]] + chord["degree"] % 3


def loop_score(loop):
    """Aggregate chord points, tempo decades, and the key number."""
    total = 0
    for chord in loop["chords"].values():
        total += chord_points(chord)
    return total + loop["tempo"] // 10 + loop["key"]


def quality_counts(loop):
    """Count qualities in canonical vocabulary order."""
    counts = {quality: 0 for quality in QUALITIES}
    for chord in loop["chords"].values():
        counts[chord["quality"]] += 1
    return counts


def is_dense(loop):
    """Apply the policy threshold used by report status."""
    beats = sum(chord["beats"] for chord in loop["chords"].values())
    augmented = sum(1 for chord in loop["chords"].values() if chord["quality"] == "aug")
    return beats > 32 or augmented > 1


def event_line(loop_id, slot, chord):
    """Render a filter result without locale-sensitive data."""
    return "EVENT {} {} degree={} quality={} beats={}".format(
        loop_id, slot, chord["degree"], chord["quality"], chord["beats"]
    )
