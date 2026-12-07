"""Integer scoring, statistical rollups and canonical output formatters."""

from domain import STATUS_MERGED


def clamp(value, low, high):
    """Bound an integer inside an inclusive range."""
    if value < low:
        return low
    if value > high:
        return high
    return value


def compute_score(workspace):
    """Health score 0..100 from coverage, priority, status and conflicts."""
    coverage = workspace.coverage_bp()
    base = (coverage * 70) // 10000
    bonus = workspace.priority * 4
    if workspace.status == STATUS_MERGED:
        bonus += 10
    raw = base + bonus - workspace.conflicts * 6
    return clamp(raw, 0, 100)


def mean_score(items):
    """Floor mean of per-workspace scores (0 for an empty set)."""
    total = 0
    for workspace in items:
        total += compute_score(workspace)
    if not items:
        return 0
    return total // len(items)


def median_lines(items):
    """Integer median of line counts (lower middle for even sizes)."""
    if not items:
        return 0
    ordered = sorted(workspace.lines for workspace in items)
    middle = (len(ordered) - 1) // 2
    if len(ordered) % 2 == 1:
        return ordered[middle]
    return (ordered[middle] + ordered[middle + 1]) // 2


def percentile_score(items, pct):
    """Nearest-floor percentile of the score distribution (pct 0..100)."""
    if not items:
        return 0
    ordered = sorted(compute_score(workspace) for workspace in items)
    index = ((len(ordered) - 1) * pct) // 100
    return ordered[index]


def format_detail(workspace):
    """One canonical DETAIL line for REPORT."""
    return (
        "DETAIL id=%s owner=%s lines=%d reviewed=%d coverage_bp=%d "
        "conflicts=%d priority=%d status=%s rev=%d score=%d"
        % (
            workspace.eid,
            workspace.owner,
            workspace.lines,
            workspace.reviewed,
            workspace.coverage_bp(),
            workspace.conflicts,
            workspace.priority,
            workspace.status,
            workspace.rev,
            compute_score(workspace),
        )
    )


def format_result(items):
    """Aggregate header emitted ahead of every FILTER projection."""
    return "RESULT count=%d mean=%d max=%d p90=%d median_lines=%d" % (
        len(items),
        mean_score(items),
        percentile_score(items, 100),
        percentile_score(items, 90),
        median_lines(items),
    )


def format_row(rank, workspace):
    """One ranked projection row."""
    return "ROW rank=%d id=%s score=%d lines=%d status=%s" % (
        rank,
        workspace.eid,
        compute_score(workspace),
        workspace.lines,
        workspace.status,
    )
