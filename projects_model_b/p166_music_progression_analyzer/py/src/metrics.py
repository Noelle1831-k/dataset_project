"""Aggregate harmonic statistics and canonical output formatting."""
from lexer import parse_int, reject_unknown

from domain import QUALITY_ORDER, progression_text


def render_track(track):
    """Format one track on the stable line protocol."""
    return "TRACK id=%s key=%s mode=%s len=%d tension=%d complexity=%d density=%d chords=%s" % (
        track.ident, track.key, track.mode, track.length, track.tension,
        track.complexity, track.density, progression_text(track.chords))


def integer_mean(values):
    """Floor the arithmetic mean of a non-empty integer list."""
    return sum(values) // len(values)


def integer_median(values):
    """Lower median for even counts, exact middle for odd counts."""
    ordered = sorted(values)
    middle = len(ordered) // 2
    if len(ordered) % 2:
        return ordered[middle]
    return (ordered[middle - 1] + ordered[middle]) // 2


def metric_line(label, values):
    """Render one mean/median/min/max aggregate row."""
    if not values:
        return "%s mean=0 median=0 min=0 max=0" % label
    return "%s mean=%d median=%d min=%d max=%d" % (
        label, integer_mean(values), integer_median(values),
        min(values), max(values))


def apply_report(registry, args):
    """Render global distribution and harmonic leaderboard."""
    reject_unknown(args, {"top"})
    top = parse_int(args.get("top", "3"), 0, 10)
    tracks = registry.values()
    major, minor = registry.counters()
    lengths = [track.length for track in tracks]
    tensions = [track.tension for track in tracks]
    complexities = [track.complexity for track in tracks]
    lines = ["REPORT tracks=%d chords=%d major=%d minor=%d" %
             (len(tracks), sum(lengths), major, minor)]
    lines.append(metric_line("LENGTH", lengths))
    lines.append(metric_line("TENSION", tensions))
    lines.append(metric_line("COMPLEXITY", complexities))
    counts = [0] * len(QUALITY_ORDER)
    for track in tracks:
        for chord in track.chords:
            counts[QUALITY_ORDER.index(chord.quality)] += 1
    fields = ["%s=%d" % (name, counts[index])
              for index, name in enumerate(QUALITY_ORDER)]
    lines.append("QUALITY " + " ".join(fields))
    leaders = sorted(tracks, key=lambda item: item.ident)
    leaders.sort(key=lambda item: item.tension, reverse=True)
    leaders.sort(key=lambda item: item.complexity, reverse=True)
    for rank, track in enumerate(leaders[:top], 1):
        lines.append("TOP %d id=%s complexity=%d" %
                     (rank, track.ident, track.complexity))
    return lines
