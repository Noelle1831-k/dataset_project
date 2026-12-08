import lexer

ORDERS = {"id", "cases", "coverage", "cases_desc", "coverage_desc"}
METRICS = {"coverage", "cases", "deficit"}


def _row_line(row):
    return "ROW %s kind=%s cases=%d coverage=%d" % (
        row.sid, row.kind, row.cases, row.coverage)


def filter_rows(reg, fields):
    """Apply range predicates, deterministic multi-key ordering and a limit."""
    lexer.require_subset(fields, ("kind", "min_cov", "max_cases", "order", "limit"))
    kind = fields.get("kind")
    if kind is not None and kind not in lexer.KINDS:
        raise lexer.LexError("ARG")
    min_cov = lexer.parse_int(fields["min_cov"], 0, 10000) if "min_cov" in fields else 0
    max_cases = lexer.parse_int(fields["max_cases"], 0, 100000) if "max_cases" in fields else 100000
    order = fields.get("order", "id")
    if order not in ORDERS:
        raise lexer.LexError("ARG")
    limit = lexer.parse_int(fields["limit"], 1, 100) if "limit" in fields else 20
    rows = [row for row in reg.all_rows()
            if (kind is None or row.kind == kind)
            and row.coverage >= min_cov and row.cases <= max_cases]
    if order == "cases":
        rows.sort(key=lambda row: (row.cases, row.sid))
    elif order == "coverage":
        rows.sort(key=lambda row: (row.coverage, row.sid))
    elif order == "cases_desc":
        rows.sort(key=lambda row: (-row.cases, row.sid))
    elif order == "coverage_desc":
        rows.sort(key=lambda row: (-row.coverage, row.sid))
    else:
        rows.sort(key=lambda row: row.sid)
    rows = rows[:limit]
    lines = ["FILTER %d" % len(rows)]
    lines.extend(_row_line(row) for row in rows)
    return lines


def score_for(row, metric):
    if metric == "coverage":
        return row.coverage
    if metric == "cases":
        return row.cases
    return ((10000 - row.coverage) * row.cases) // 1000


def rank_rows(reg, fields):
    """Build a top-K leaderboard by integer score, then suite id."""
    lexer.require_subset(fields, ("metric", "limit"))
    metric = fields.get("metric", "coverage")
    if metric not in METRICS:
        raise lexer.LexError("ARG")
    limit = lexer.parse_int(fields["limit"], 1, 100) if "limit" in fields else 5
    scored = [(score_for(row, metric), row.sid) for row in reg.all_rows()]
    scored.sort(key=lambda pair: (-pair[0], pair[1]))
    scored = scored[:limit]
    lines = ["RANK %d" % len(scored)]
    for position, (score, sid) in enumerate(scored, 1):
        lines.append("ROW %d id=%s score=%d" % (position, sid, score))
    return lines
