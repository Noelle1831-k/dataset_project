"""Aggregate statistics with exact integer arithmetic."""


def bps_of(covered, total):
    """Coverage in basis points, floored; never divides by zero."""
    if total <= 0:
        return 0
    return (covered * 10000) // total


def median_int(values):
    """Lower-median style integer median (average of middles, floored)."""
    if not values:
        return 0
    ordered = sorted(values)
    n = len(ordered)
    mid = n // 2
    if n % 2 == 1:
        return ordered[mid]
    return (ordered[mid - 1] + ordered[mid]) // 2


def summary_line(store):
    """Global coverage roll-up across every registered file."""
    files = len(store.file_order)
    covered = 0
    per_file = []
    for fid in store.file_order:
        src = store.files[fid]
        own = store.covered(fid)
        covered += own
        per_file.append(bps_of(own, src.total))
    total = store.grand_total
    overall = bps_of(covered, total)
    mean = (sum(per_file) // files) if files > 0 else 0
    median = median_int(per_file)
    full = 0
    empty = 0
    for bps in per_file:
        if bps == 10000:
            full += 1
        elif bps == 0:
            empty += 1
    return "STATS files=%d covered=%d/%d bps=%d mean=%d median=%d full=%d empty=%d" % (
        files,
        covered,
        total,
        overall,
        mean,
        median,
        full,
        empty,
    )
