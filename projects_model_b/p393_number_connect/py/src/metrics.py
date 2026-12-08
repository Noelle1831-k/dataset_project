"""Statistical rollups and canonical output formatters."""


def sorted_lengths(paths):
    """Ascending chain lengths for percentile work."""
    vals = []
    for path in paths:
        vals.append(path.length())
    vals.sort()
    return vals


def mean_of(vals):
    """Non-negative integer floor mean."""
    if not vals:
        return 0
    total = 0
    for val in vals:
        total += val
    return total // len(vals)


def median_of(vals):
    """Integer median with floor averaging for even counts."""
    count = len(vals)
    if count == 0:
        return 0
    mid = count // 2
    if count % 2 == 1:
        return vals[mid]
    return (vals[mid - 1] + vals[mid]) // 2


def percentile_of(vals, pct):
    """Nearest-rank percentile over a pre-sorted integer list."""
    count = len(vals)
    if count == 0:
        return 0
    rank = (pct * count + 99) // 100
    if rank < 1:
        rank = 1
    if rank > count:
        rank = count
    return vals[rank - 1]


def summarize(paths):
    """Bundle count/mean/median/p90/best for the STATS line."""
    lengths = sorted_lengths(paths)
    scores = [p.score for p in paths]
    best = 0
    for score in scores:
        if score > best:
            best = score
    return {
        "paths": len(lengths),
        "mean": mean_of(lengths),
        "median": median_of(lengths),
        "p90": percentile_of(lengths, 90),
        "best": best,
    }


def render_path(path):
    """One canonical leaderboard row."""
    return "PATH head={} len={} score={}".format(path.head, path.length(), path.score)


def render_rows(paths):
    """Render every chain as its own output line."""
    lines = []
    for path in paths:
        lines.append(render_path(path))
    return lines
