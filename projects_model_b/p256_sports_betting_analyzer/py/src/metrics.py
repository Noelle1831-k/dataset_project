"""Statistical rollups and canonical report formatting."""
from domain import model_probabilities, STATUSES
from search import top_edge


def average(values):
    """Non-negative integer floor mean, safe for an empty sequence."""
    if not values:
        return 0
    total = 0
    for value in values:
        total += value
    return total // len(values)


def median(values):
    """Lower-middle median for odd counts; floor pair mean for even counts."""
    if not values:
        return 0
    ordered = sorted(values)
    middle = len(ordered) // 2
    if len(ordered) % 2:
        return ordered[middle]
    return (ordered[middle - 1] + ordered[middle]) // 2


def percentile(values, percent):
    """Nearest-rank percentile using the inclusive sorted position."""
    if not values:
        return 0
    ordered = sorted(values)
    index = ((len(ordered) - 1) * percent) // 100
    return ordered[index]


def outlier_count(values):
    """Count values farther than 250 bp from the integer mean."""
    if len(values) < 3:
        return 0
    mean = average(values)
    return sum(1 for value in values if abs(value - mean) > 250)


def summarize(matches):
    """Produce all REPORT aggregate fields in one deterministic pass."""
    home_probs = [model_probabilities(match)[0] for match in matches]
    edge_values = [top_edge(match) for match in matches]
    counts = {status: 0 for status in STATUSES}
    for match in matches:
        counts[match.status] += 1
    top = "-"
    if matches:
        winner = sorted(matches, key=lambda item: (-top_edge(item), item.match_id))[0]
        top = winner.match_id
    return {
        "matches": len(matches), "open": counts["OPEN"],
        "void": counts["VOID"], "settled": counts["SETTLED"],
        "avg_home": average(home_probs), "median_edge": median(edge_values),
        "p90_edge": percentile(edge_values, 90), "outliers": outlier_count(edge_values),
        "top": top,
    }


def render_report(summary):
    """Render the canonical one-line REPORT response."""
    return ("OK REPORT matches={matches} open={open} void={void} "
            "settled={settled} avg_home={avg_home} median_edge={median_edge} "
            "p90_edge={p90_edge} outliers={outliers} top={top}").format(**summary)


def render_filter_row(match, probability, edge):
    return ("ROW id={} league={} status={} prob={} edge={}"
            .format(match.match_id, match.league, match.status, probability, edge))
