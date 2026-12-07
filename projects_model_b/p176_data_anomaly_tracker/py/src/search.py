"""Predicate filtering, deterministic ranking and top-K projection."""
from domain import SCORE_MAX, status_of
from lexer import ParseError, collect_params, parse_int

SORTS = ("score", "id", "samples", "alerts")


def _matches(series, metric, status, min_score):
    """Evaluate all active filter predicates for one stream."""
    if metric is not None and series.metric != metric:
        return False
    if status is not None and status_of(series.score) != status:
        return False
    return series.score >= min_score


def _sort_key(series, order):
    """Build a stable descending key except for the id ordering."""
    samples = len(series.values)
    if order == "id":
        return (series.ident,)
    if order == "samples":
        return (-samples, series.ident)
    if order == "alerts":
        return (-series.alerts, series.ident)
    return (-series.score, series.ident)


def apply_filter(registry, tokens):
    """Select, order and render the bounded filter result set."""
    params = collect_params(tokens)
    allowed = {"metric", "status", "min_score", "sort", "limit"}
    if not set(params).issubset(allowed):
        raise ParseError("BAD_ARG")
    metric = params.get("metric")
    status = params.get("status", "").upper() or None
    if status is not None and status not in ("ALERT", "NORMAL"):
        raise ParseError("BAD_ARG")
    min_score = parse_int(params.get("min_score", "0"), 0, SCORE_MAX)
    order = params.get("sort", "score").lower()
    if order not in SORTS:
        raise ParseError("BAD_ARG")
    limit = parse_int(params.get("limit", "10"), 1, 100)
    rows = [s for s in registry.all() if _matches(s, metric, status, min_score)]
    rows.sort(key=lambda s: _sort_key(s, order))
    rows = rows[:limit]
    lines = [f"FILTER count={len(rows)}"]
    for series in rows:
        samples = len(series.values)
        lines.append(
            "ROW id={} metric={} status={} score={} samples={} alerts={}".format(
                series.ident, series.metric, status_of(series.score),
                series.score, samples, series.alerts
            )
        )
    return lines
