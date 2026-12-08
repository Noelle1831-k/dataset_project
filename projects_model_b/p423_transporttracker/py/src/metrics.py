"""Statistical rollups and canonical line formatters for reports."""

import domain
import lexer

OUTLIER_BAND_X2 = 1200
P90_TENTHS = 9
P90_DIVISOR = 10


def trunc_div(total, count):
    """Divide toward zero regardless of sign (portable across languages)."""
    if count <= 0:
        return 0
    if total >= 0:
        return total // count
    return -((-total) // count)


def average(values):
    """Integer mean truncated toward zero."""
    return trunc_div(sum(values), len(values))


def median_x2(values):
    """Twice the median, kept integral so even counts never round."""
    ordered = sorted(values)
    n = len(ordered)
    if n == 0:
        return 0
    if n % 2 == 1:
        return ordered[n // 2] * 2
    return ordered[n // 2 - 1] + ordered[n // 2]


def p90(values):
    """Nearest-rank 90th percentile of the sorted delay distribution."""
    ordered = sorted(values)
    n = len(ordered)
    if n == 0:
        return 0
    index = (P90_TENTHS * (n - 1)) // P90_DIVISOR
    return ordered[index]


def outliers(values):
    """Count delays whose doubled distance from the median exceeds the band."""
    if not values:
        return 0
    mid_x2 = median_x2(values)
    count = 0
    for value in values:
        if abs(value * 2 - mid_x2) > OUTLIER_BAND_X2:
            count += 1
    return count


def render_report(repo):
    """Render the fixed eight-line fleet report block."""
    records = repo.records()
    if not records:
        raise lexer.LexError(lexer.ERR_EMPTY, "registry")
    delays = [vehicle.delay_sec for vehicle in records]
    scores = [domain.score_of(vehicle) for vehicle in records]
    lines = ["COUNT " + str(len(records))]
    for mode in domain.MODES:
        lines.append("MODE {0} {1}".format(mode, repo.mode_count(mode)))
    lines.append("TOTAL_PASSENGERS {0}".format(repo.total_passengers()))
    lines.append("AVG_DELAY {0}".format(average(delays)))
    lines.append("MEDIAN_DELAY_X2 {0}".format(median_x2(delays)))
    lines.append("MAX_DELAY {0}".format(max(delays)))
    lines.append("MIN_DELAY {0}".format(min(delays)))
    lines.append("AVG_SCORE {0}".format(average(scores)))
    lines.append("P90_DELAY {0}".format(p90(delays)))
    lines.append("OUTLIERS {0}".format(outliers(delays)))
    return lines
