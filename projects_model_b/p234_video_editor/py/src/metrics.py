"""Statistical timeline rollups and deterministic report formatting."""
from lexer import int_field, parse_kv


def active_clips(registry):
    """Return live clips in stable insertion order."""
    result = []
    for ident in registry.order:
        clip = registry.clips.get(ident)
        if clip is not None:
            result.append(clip)
    return result


def occupied_length(clips):
    """Measure the union length of half-open timeline intervals."""
    intervals = [(clip.start, clip.start + clip.duration) for clip in clips]
    intervals.sort()
    occupied = 0
    start = None
    end = None
    for left, right in intervals:
        if start is None:
            start, end = left, right
        elif left <= end:
            if right > end:
                end = right
        else:
            occupied += end - start
            start, end = left, right
    if start is not None:
        occupied += end - start
    return occupied


def percentile(values, percent):
    """Nearest-rank percentile with a non-negative integer index."""
    if not values:
        return 0
    ordered = sorted(values)
    return ordered[((len(ordered) - 1) * percent) // 100]


def median_value(values):
    """Lower-middle median, averaging the two middles with floor division."""
    if not values:
        return 0
    ordered = sorted(values)
    middle = len(ordered) // 2
    if len(ordered) % 2 == 1:
        return ordered[middle]
    return (ordered[middle - 1] + ordered[middle]) // 2


def asset_ranking(clips):
    """Aggregate clip duration by asset and order by duration then id."""
    totals = {}
    for clip in clips:
        if clip.asset not in totals:
            totals[clip.asset] = [0, 0]
        totals[clip.asset][0] += clip.duration
        totals[clip.asset][1] += 1
    ranking = [(asset, pair[0], pair[1]) for asset, pair in totals.items()]
    ranking.sort(key=lambda row: (-row[1], row[0]))
    return ranking


def run_report(registry, tokens):
    """Execute REPORT and produce aggregate and TOP lines."""
    values = parse_kv(tokens, ("top",), ())
    top = int_field(values, "top", 3, 0, 5)
    clips = active_clips(registry)
    total = sum(clip.duration for clip in clips)
    occupied = occupied_length(clips)
    count = len(clips)
    mean = total // count if count else 0
    median = median_value([clip.duration for clip in clips])
    p95 = percentile([clip.duration for clip in clips], 95)
    effects = sum(1 for clip in clips if clip.effect != "none")
    gain = sum(clip.gain for clip in clips)
    density = occupied * 10000 // total if total else 0
    header = ("OK REPORT assets=%d clips=%d total_ms=%d occupied_ms=%d "
              "overlap_ms=%d mean_ms=%d median_ms=%d p95_ms=%d effects=%d "
              "gain_bp=%d density_bp=%d" %
              (registry.asset_count(), count, total, occupied, total - occupied,
               mean, median, p95, effects, gain, density))
    lines = [header]
    for rank, (asset, duration, uses) in enumerate(
            asset_ranking(clips)[:top], start=1):
        lines.append("TOP rank=%d asset=%s ms=%d clips=%d" %
                     (rank, asset, duration, uses))
    return lines
