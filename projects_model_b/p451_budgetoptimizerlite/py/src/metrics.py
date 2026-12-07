"""Statistical rollups, error formatting and report line builders."""

from search import count_over, top_k

TOP_SIZE = 3
P90_NUM = 90
P90_DEN = 100
BPS_DEN = 10000


def err_syntax(usage):
    """Format a syntax error carrying the expected usage string."""
    return "ERR SYNTAX %s" % usage


def err_bad_arg(field):
    """Format an argument validation error for the named field."""
    return "ERR BAD_ARG %s" % field


def err_dup_id(ident):
    """Format a duplicate identifier error."""
    return "ERR DUP_ID %s" % ident


def err_no_id(ident):
    """Format a missing identifier error."""
    return "ERR NO_ID %s" % ident


def err_unknown(head):
    """Format an unrecognised command verb error."""
    return "ERR UNKNOWN_CMD %s" % head


def floor_bps(spent, limit):
    """Floored basis-point ratio, guarded against a zero denominator."""
    if limit <= 0:
        return 0
    return (spent * BPS_DEN) // limit


def median_of(values):
    """Integer median; the even case floors the mean of the middle pair."""
    if not values:
        return 0
    ordered = sorted(values)
    n = len(ordered)
    mid = n // 2
    if n % 2 == 1:
        return ordered[mid]
    return (ordered[mid - 1] + ordered[mid]) // 2


def percentile90(values):
    """Nearest-rank 90th percentile over non-negative integers."""
    if not values:
        return 0
    ordered = sorted(values)
    n = len(ordered)
    rank = (P90_NUM * n + P90_DEN - 1) // P90_DEN
    if rank < 1:
        rank = 1
    if rank > n:
        rank = n
    return ordered[rank - 1]


def summarise(values):
    """Build mean/median/p90/max/min statistics for the spent column."""
    n = len(values)
    if n == 0:
        return {"mean": 0, "median": 0, "p90": 0, "max": 0, "min": 0}
    total = 0
    for value in values:
        total += value
    return {
        "mean": total // n,
        "median": median_of(values),
        "p90": percentile90(values),
        "max": max(values),
        "min": min(values),
    }


def render_summary(registry, alerts):
    """Render the global SUMMARY line."""
    envelopes = registry.items()
    limit = registry.total_limit()
    spent = registry.total_spent()
    lines = ["SUMMARY envelopes=%d limit=%d spent=%d remaining=%d util=%d over=%d near=%d alerts=%d" % (
        len(envelopes), limit, spent, limit - spent, floor_bps(spent, limit),
        count_over(envelopes), registry.count_status("NEAR"), alerts)]
    return lines


def render_stats(values):
    """Render the STATS line from aggregated statistics."""
    stats = summarise(values)
    return "STATS mean=%d median=%d p90=%d max=%d min=%d" % (
        stats["mean"], stats["median"], stats["p90"], stats["max"], stats["min"])


def render_top(envelopes, k):
    """Render up to k TOP leaderboard lines."""
    leaders = top_k(envelopes, k)
    if not leaders:
        return ["TOP k=0"]
    lines = []
    for idx, env in enumerate(leaders, start=1):
        lines.append("TOP k=%d id=%s util=%d spent=%d" % (
            idx, env.ident, env.util_bps(), env.spent))
    return lines


def build_report(registry, alerts):
    """Assemble the full REPORT response block."""
    envelopes = registry.items()
    lines = render_summary(registry, alerts)
    lines.append(render_stats(registry.spent_values()))
    lines.extend(render_top(envelopes, TOP_SIZE))
    return lines
