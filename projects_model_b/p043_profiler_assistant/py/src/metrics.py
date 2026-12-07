"""Integer statistical rollups and profiler report formatting."""

from domain import METRIC_NAMES


def mean(values):
    """Round a non-negative integer mean half up."""
    count = len(values)
    return (sum(values) + count // 2) // count if count else 0


def median(values):
    """Return the floor of the middle pair for even samples."""
    ordered = sorted(values)
    count = len(ordered)
    if not count:
        return 0
    middle = count // 2
    if count % 2:
        return ordered[middle]
    return (ordered[middle - 1] + ordered[middle]) // 2


def percentile(values, percent):
    """Nearest-rank percentile with a clamped one-based rank."""
    ordered = sorted(values)
    if not ordered:
        return 0
    rank = (percent * len(ordered) + 99) // 100
    return ordered[max(0, min(rank - 1, len(ordered) - 1))]


def outlier_count(values):
    """Count CPU samples above the p75 + 2*IQR fence."""
    if not values:
        return 0
    q25 = percentile(values, 25)
    q75 = percentile(values, 75)
    fence = q75 + 2 * (q75 - q25)
    return sum(1 for value in values if value > fence)


def profile_lines(profile, repository):
    """Format a single-record hotspot report with its competition rank."""
    others = repository.all_sorted()
    rank = 1
    for record in others:
        if record.hotspot() > profile.hotspot() or (
                record.hotspot() == profile.hotspot() and record.id < profile.id):
            rank += 1
    return [
        "OK REPORT id=%s" % profile.id,
        "PROFILE id=%s cpu=%d mem=%d io=%d calls=%d total=%d hotspot=%d" % (
            profile.id, profile.cpu, profile.mem, profile.io, profile.calls,
            profile.total(), profile.hotspot()),
        "POSITION id=%s rank=%d of=%d" % (profile.id, rank, len(others)),
    ]


def aggregate_lines(repository):
    """Format aggregate distribution metrics for the live registry."""
    records = repository.all_sorted()
    lines = ["OK REPORT count=%d" % len(records)]
    if not records:
        return lines
    pieces = []
    for name in METRIC_NAMES:
        values = [record.metric(name) for record in records]
        pieces.append("%s_mean=%d" % (name, mean(values)))
        pieces.append("%s_median=%d" % (name, median(values)))
        pieces.append("%s_p90=%d" % (name, percentile(values, 90)))
    cpu_values = [record.cpu for record in records]
    pieces.append("outliers=%d" % outlier_count(cpu_values))
    lines.append("SUMMARY " + " ".join(pieces))
    return lines
