"""Aggregate statistics: integer mean, extrema and mood histogram.""" 

from store import MOODS


class Stats:
    """Immutable aggregate snapshot of the whole store."""

    def __init__(self):
        self.count = 0
        self.total = 0
        self.mean = 0
        self.maximum = 0
        self.minimum = 0
        self.histogram = {}

    def mood_count(self, mood):
        if mood in self.histogram:
            return self.histogram[mood]
        return 0


def compute_stats(tracks):
    """Fold every track into integer aggregates; empty store yields zeros."""
    stats = Stats()
    stats.count = len(tracks)
    if stats.count == 0:
        for mood in MOODS:
            stats.histogram[mood] = 0
        return stats
    stats.maximum = tracks[0].score
    stats.minimum = tracks[0].score
    for track in tracks:
        stats.total += track.score
        if track.score > stats.maximum:
            stats.maximum = track.score
        if track.score < stats.minimum:
            stats.minimum = track.score
        if track.mood in stats.histogram:
            stats.histogram[track.mood] += 1
        else:
            stats.histogram[track.mood] = 1
    stats.mean = stats.total // stats.count
    return stats


def format_stats(stats):
    """Canonical STAT line: count mean max min tuple counts."""
    pieces = ["OK", "STAT", str(stats.count), str(stats.mean), str(stats.maximum), str(stats.minimum)]
    pieces.append(str(stats.mood_count("euphoric")))
    pieces.append(str(stats.mood_count("calm")))
    pieces.append(str(stats.mood_count("energetic")))
    return " ".join(pieces)


def spread(stats):
    """max - min, clamped at zero for defensive arithmetic."""
    if stats.count == 0:
        return 0
    if stats.maximum < stats.minimum:
        return 0
    return stats.maximum - stats.minimum


def dominant_mood(stats):
    """Highest-count mood with lexicographic tie-break; '-' when empty."""
    winner = "-"
    best = 0
    for mood in MOODS:
        count = stats.mood_count(mood)
        if count > best:
            best = count
            winner = mood
    return winner


def histogram_lines(stats):
    """Non-zero mood buckets rendered as `<mood> <count>` lines."""
    lines = []
    for mood in MOODS:
        count = stats.mood_count(mood)
        if count == 0:
            continue
        lines.append(mood + " " + str(count))
    return lines
