"""Integer statistical rollups and shared output header formatting."""


def mean(values):
    """Floor mean over a non-negative integer sample."""
    if not values:
        return 0
    total = 0
    for value in values:
        total += value
    return total // len(values)


def median(values):
    """Lower-middle floor median, symmetric across the four languages."""
    if not values:
        return 0
    data = sorted(values)
    size = len(data)
    if size % 2 == 1:
        return data[size // 2]
    return (data[size // 2 - 1] + data[size // 2]) // 2


def percentile(values, pct):
    """Nearest-rank percentile using integer index arithmetic."""
    if not values:
        return 0
    data = sorted(values)
    index = (len(data) - 1) * pct // 100
    return data[index]


def summarize(notes):
    """Rollup over note word counts; empty input yields zeros."""
    words = [note.words for note in notes]
    return {
        "count": len(words),
        "mean": mean(words),
        "median": median(words),
        "p90": percentile(words, 90),
    }


def header(label, pairs):
    """Render `<LABEL> key=value ...` from an ordered pair list."""
    if not pairs:
        return label
    parts = []
    for key, value in pairs:
        if type(value) is int:
            parts.append("%s=%d" % (key, value))
        else:
            parts.append("%s=%s" % (key, value))
    return label + " " + " ".join(parts)
