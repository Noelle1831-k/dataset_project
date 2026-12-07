"""Statistical rollups and canonical line formatters."""

from search import lower_median, spread_of


def mean_of(values):
    """Integer floor mean, zero for an empty sample."""
    if not values:
        return 0
    total = 0
    for value in values:
        total += value
    return total // len(values)


def compute_summary(registry):
    """Assemble the STATS payload from live registry counters."""
    rows = registry.all_rows()
    total = len(rows)
    ready, deployed, kia = registry.status_counts()
    shots, hits, score = registry.totals()
    skills = []
    scores = []
    for row in rows:
        skills.append(row.skill)
        scores.append(row.score)
    best = registry.best_by_score()
    best_id = "NONE" if best is None else best.oid
    return (
        total, ready, deployed, kia, shots, hits, score,
        mean_of(skills), lower_median(scores), spread_of(scores), best_id,
    )


def render_stats(summary):
    """Render the single canonical STATS response line."""
    return ("OK STATS total=%d ready=%d deployed=%d kia=%d shots=%d hits=%d "
            "score=%d mean_skill=%d median_score=%d spread=%d best=%s"
            % summary)


def render_query(row):
    """Render one QUERY response line."""
    return ("OK QUERY %s rifle=%s status=%s shots=%d hits=%d score=%d"
            % (row.oid, row.rifle, row.status, row.shots, row.hits, row.score))


def render_engage(oid, hit, points, total):
    """Render the ENGAGE response payload."""
    return ("OK ENGAGE %s hit=%d points=%d total=%d"
            % (oid, hit, points, total))


def render_row(row):
    """Render one FILTER row line."""
    return "ROW %s %s %d %d" % (row.oid, row.status, row.skill, row.score)


def render_filter_result(rows):
    """Render the trailing FILTER acknowledgement."""
    return "OK FILTER %d" % len(rows)


def render_history(entries):
    """Render retained journal entries as HIST lines."""
    lines = []
    for seq, command, arg in entries:
        lines.append("HIST %d %s %s" % (seq, command, arg))
    return lines


def summarize_ratio(hits, shots):
    """Scaled accuracy in basis points, integer-only, zero for no shots."""
    if shots <= 0:
        return 0
    return (hits * 10000) // shots
