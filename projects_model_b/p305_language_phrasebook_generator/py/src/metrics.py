"""Integer mastery metrics and canonical summary formatting."""


def mastery_bp(correct, attempts):
    """Return non-negative mastery in basis points using floor division."""
    if attempts <= 0:
        return 0
    return (correct * 10000) // attempts


def summarize(scores):
    """Compute count, mean, median, max and min with integer arithmetic."""
    ordered = sorted(scores)
    if not ordered:
        return {"count": 0, "mean": 0, "median": 0, "max": 0, "min": 0}
    total = 0
    for value in ordered:
        total += value
    middle = len(ordered) // 2
    if len(ordered) % 2 == 1:
        median = ordered[middle]
    else:
        median = (ordered[middle - 1] + ordered[middle]) // 2
    return {"count": len(ordered), "mean": total // len(ordered),
            "median": median, "max": ordered[-1], "min": ordered[0]}


def summary_line(scores):
    """Render the SUMMARY line consumed by all language ports."""
    stats = summarize(scores)
    return "SUMMARY count=%d mean=%d median=%d max=%d min=%d" % (
        stats["count"], stats["mean"], stats["median"],
        stats["max"], stats["min"])
