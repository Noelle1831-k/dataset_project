"""Integer statistical rollups and canonical protocol output formatters."""


def mean_of(values):
    """Floor-average of a non-negative integer sample, 0 when empty."""
    if not values:
        return 0
    return sum(values) // len(values)


def median_of(values):
    """Lower-middle average median, computed without any float step."""
    if not values:
        return 0
    ordered = sorted(values)
    mid = len(ordered) // 2
    if len(ordered) % 2 == 1:
        return ordered[mid]
    return (ordered[mid - 1] + ordered[mid]) // 2


def percentile_of(values, pct):
    """Nearest-rank percentile using exact integer index arithmetic."""
    if not values:
        return 0
    ordered = sorted(values)
    index = (pct * (len(ordered) - 1)) // 100
    return ordered[index]


def score_parts(reg):
    """Return (base, bonus, total) for the current registry snapshot."""
    base = reg.stars * 120
    bonus = 0
    if reg.finished:
        budget = (reg.rows + reg.cols) * 4
        bonus = reg.level * 50 + max(0, budget - reg.steps * 2)
    total = max(0, base + bonus - reg.steps * 3)
    return base, bonus, total


def state_lines(reg):
    """Render the canonical STATE snapshot line."""
    _, _, total = score_parts(reg)
    return ["STATE level={} at={},{} steps={} stars={}/{} finished={} score={}".format(
        reg.level, reg.row, reg.col, reg.steps, reg.stars, reg.star_total,
        1 if reg.finished else 0, total)]


def score_lines(reg):
    """Render the canonical SCORE breakdown line."""
    base, bonus, total = score_parts(reg)
    return ["SCORE level={} stars={} steps={} finished={} base={} bonus={} total={}".format(
        reg.level, reg.stars, reg.steps, 1 if reg.finished else 0,
        base, bonus, total)]


def stats_lines(reg):
    """Render aggregate movement and collection statistics."""
    samples = reg.collected_distances
    return ["STATS moves={} collects={} undos={} stars={} mean={} median={} p95={}".format(
        reg.moves, reg.collects, reg.undos, reg.stars,
        mean_of(samples), median_of(samples), percentile_of(samples, 95))]
