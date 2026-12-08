"""Predicate filtering, multi-key ordering, and top-K projection."""

from domain import ST_BAD_ARG, ST_RANGE, ST_OK, valid_id
from lexer import LexError, parse_top, parse_value, require
from metrics import (format_row, latest_value, mean_value, trend_value)


def _sort_key(mode, series):
    if mode == "mean":
        return (mean_value(series), series.series_id)
    if mode == "latest":
        return (latest_value(series), series.series_id)
    if mode == "trend":
        return (trend_value(series), series.series_id)
    return (series.series_id,)


def filter_lines(registry, args):
    """Filter by inclusive mean range and render sorted ROW records."""
    require(args, ("min", "max", "sort", "top"), ("min", "max"))
    low = parse_value(args["min"])
    high = parse_value(args["max"])
    if low > high:
        raise LexError("RANGE")
    mode = args.get("sort", "id").lower()
    if mode not in ("id", "mean", "latest", "trend"):
        return ST_BAD_ARG, []
    limit = parse_top(args["top"]) if "top" in args else None
    selected = []
    for series in registry.ordered():
        if not series.values:
            continue
        average = mean_value(series)
        if low <= average <= high:
            selected.append(series)
    selected.sort(key=lambda item: _sort_key(mode, item))
    if limit is not None and limit < len(selected):
        selected = selected[:limit]
    lines = ["RESULT count={} total={}".format(len(selected), registry.total_points())]
    for series in selected:
        lines.append(format_row(series))
    return ST_OK, lines
