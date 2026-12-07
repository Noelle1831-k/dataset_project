"""Statistical rollups and canonical output formatters."""
def render_row(project):
    """Render one filtered project row."""
    return ("ROW id=%s fmt=%s status=%s cues=%d chars=%d cost=%d coverage=%d"
            % (project.pid, project.fmt, project.status,
               project.cues, project.chars, project.cost, project.coverage))


def render_project(project):
    """Render the single-project report form."""
    return ("STAT id=%s cues=%d chars=%d cost=%d coverage=%d rev=%d status=%s segs=%d"
            % (project.pid, project.cues, project.chars, project.cost,
               project.coverage, project.rev, project.status, project.segs))


def median_of(values):
    """Lower median for even sizes using integer floor division."""
    if not values:
        return 0
    ordered = sorted(values)
    size = len(ordered)
    if size % 2 == 1:
        return ordered[size // 2]
    return (ordered[size // 2 - 1] + ordered[size // 2]) // 2


def percentile(values, pct):
    """Nearest-rank percentile on the lower index, integer only."""
    if not values:
        return 0
    ordered = sorted(values)
    idx = ((len(ordered) - 1) * pct) // 100
    return ordered[idx]


def render_totals(registry):
    """Render the registry-wide statistical report."""
    count, cues, chars, cost = registry.totals()
    costs = [p.cost for p in registry.all_sorted()]
    mean = cost // count if count else 0
    outliers = 0
    for value in costs:
        if count and value > 2 * mean:
            outliers += 1
    return ("STAT count=%d cues=%d chars=%d cost=%d mean=%d median=%d p90=%d outliers=%d"
            % (count, cues, chars, cost, mean, median_of(costs),
               percentile(costs, 90), outliers))
