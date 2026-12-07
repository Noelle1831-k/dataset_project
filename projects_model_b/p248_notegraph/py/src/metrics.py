"""Graph statistics, percentile rollups, and influence leaderboard formatting."""

from lexer import read_int, require_args


def _mean(total, count):
    """Return a safe non-negative integer mean."""
    return total // count if count else 0


def _median(sorted_weights):
    """Return the lower median for an integer weight list."""
    if not sorted_weights:
        return 0
    return sorted_weights[(len(sorted_weights) - 1) // 2]


def _p90(sorted_weights):
    """Return the nearest-rank 90th percentile weight."""
    if not sorted_weights:
        return 0
    index = (9 * len(sorted_weights) + 9) // 10 - 1
    return sorted_weights[max(0, index)]


def render_report(registry, args):
    """Handle REPORT and return stats plus privileged influence rankings."""
    require_args(args, {"limit"})
    limit = read_int(args, "limit", 3, 1, 10)
    nodes = list(registry.nodes.values())
    weights = sorted(node.weight for node in nodes)
    total = sum(weights)
    outliers = sum(1 for weight in weights if weight > 80)
    stats = ("STATS nodes=%d edges=%d weight_sum=%d weight_mean=%d "
             "weight_median=%d weight_p90=%d outliers=%d") % (
                 len(nodes), registry.edge_count(), total, _mean(total, len(nodes)),
                 _median(weights), _p90(weights), outliers)
    ranked = []
    for node in nodes:
        score, incoming, outgoing = registry.influence(node)
        ranked.append((score, node.ident, incoming, outgoing))
    ranked.sort(key=lambda item: (-item[0], item[1]))
    lines = [stats]
    for rank, item in enumerate(ranked[:limit], 1):
        lines.append("RANK rank=%d id=%s score=%d in=%d out=%d" %
                     (rank, item[1], item[0], item[2], item[3]))
    return lines
